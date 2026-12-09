%locations

%code requires {
#include "ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "expression.h"
#include "declaration.h"
#include "assignment.h"
#include "condition.h"
#include "semantic.h"
#include "errors.h"

extern int lex_errors;
extern int check_only;

int yylex(void);
void yyerror(const char *s);

static char *current_type = NULL;

static char *canonical_type(const char *type)
{
    const char *name = type;
    if (strcmp(type, "integer") == 0) name = "int";
    else if (strcmp(type, "real") == 0) name = "float";
    else if (strcmp(type, "boolean") == 0) name = "bool";
    return strdup(name);
}

static char *append_name(char *names, const char *name)
{
    size_t old_len = names ? strlen(names) : 0;
    size_t name_len = strlen(name);
    char *result = realloc(names, old_len + name_len + (old_len ? 2 : 1));
    if (!result) { free(names); return NULL; }
    if (old_len) result[old_len++] = ',';
    memcpy(result + old_len, name, name_len + 1);
    return result;
}

static ASTNode *make_read_list(const char *names, int line, int col)
{
    char *copy = strdup(names), *name, *next;
    ASTNode *list = NULL;
    if (!copy) return NULL;
    for (name = copy; name; name = next) {
        next = strchr(name, ',');
        if (next) *next++ = '\0';
        list = append_statement(list, set_pos(create_read(name), line, col));
    }
    free(copy);
    return list;
}

/* AST node for a numeric constant ("12" or "3.5") with an optional sign */
static ASTNode *constant_node(char sign, const char *digits)
{
    Value v = operand_from_const(digits, sign == '-');

    return (v.type == VT_FLOAT) ? create_float(v.f) : create_number(v.i);
}

/* every AST node remembers where it starts, for semantic error messages */
static ASTNode *at(ASTNode *node, int line, int col)
{
    return set_pos(node, line, col);
}

/* condition node: checked once, right here, with line and column */
static ASTNode *make_cond(CondOp op, ASTNode *l, ASTNode *r, int line, int col)
{
    ASTNode *c = at(create_condition(op, l, r), line, col);

    check_condition_node(c);
    return c;
}
%}

%union {
    char *str;
    int num;
    ASTNode *node;
}

%token <str> TYPE IDF CST STR
%token IMPORT LIBRARY WRITE READ ALGORITHM VAR COLON DOT
%token PLUS MINUS MUL DIV
%token BOOL_TRUE BOOL_FALSE
%token CONSTENT ASSIGN PVG COMMA
%token BEGIN_PROG END_PROG
%token IF ELSE WHILE FOR TO DO THEN
%token EQ NE GE LE GT LT
%token AND OR NOT
%token LPAREN RPAREN
%token LBRACE RBRACE
%token LBRACKET RBRACKET

%type <num> imports
%type <str> id_names
%type <node> stmt_list stmt block else_part aexpr aterm afactor acond

%destructor { free($$); } <str>
%destructor { free_ast($$); } <node>

%%

/* -------------------------------------------------
   PROGRAM :  imports  declarations  Begin  instructions  End
   ------------------------------------------------- */

program
    : imports algorithm_header declarations begin_part stmt_list END_PROG optional_dot
      {
          if (lex_errors == 0 && sem_errors == 0 && struct_errors == 0 && !check_only)
              exec_ast($5);
          free_ast($5);
      }
    ;

algorithm_header
    : %empty
    | ALGORITHM IDF PVG { free($2); }
    ;

optional_dot
    : %empty
    | DOT
    ;

begin_part
    : BEGIN_PROG
    | %empty
      {
          struct_error(yylloc.first_line, yylloc.first_column,
                       "there is no Begin");
      }
    ;

/* -------------------------------------------------
   IMPORTS :  Import BIBSI.io ;
   ------------------------------------------------- */

imports
    : %empty
      {
          $$ = 0;
      }

    | imports import_decl
      {
          $$ = $1 + 1;
      }
    ;

import_decl
    : IMPORT LIBRARY PVG
      {
          printf("Import BIBSI.io correct!\n");
      }
    ;

/* -------------------------------------------------
   DECLARATIONS (only allowed before Begin)
   ------------------------------------------------- */

declarations
    : %empty
    | declarations declaration
    | declarations VAR
    ;

declaration
    : TYPE { current_type = canonical_type($1); free($1); } decl_list PVG
      {
          free(current_type);
          current_type = NULL;
      }

    | CONSTENT TYPE IDF ASSIGN aexpr PVG
      {
          char *type = canonical_type($2);
          declare_from_expr(type, $3, $5, 1, @3.first_line, @3.first_column);
          free_ast($5);
          free(type);
          free($2);
          free($3);
      }

    | id_names COLON TYPE PVG
      {
          char *type = canonical_type($3), *name = $1, *next;
          while (name) {
              next = strchr(name, ',');
              if (next) *next++ = '\0';
              declare_variable(type, name, NULL, @1.first_line, @1.first_column);
              name = next;
          }
          free(type);
          free($1);
          free($3);
      }
    ;

id_names
    : IDF { $$ = append_name(NULL, $1); free($1); }
    | id_names COMMA IDF { $$ = append_name($1, $3); free($3); }
    ;

decl_list
    : decl_item
    | decl_list COMMA decl_item
    ;

decl_item
    : IDF
      {
          declare_variable(current_type, $1, NULL, @1.first_line, @1.first_column);
          free($1);
      }

    | IDF ASSIGN aexpr
      {
          declare_from_expr(current_type, $1, $3, 0, @1.first_line, @1.first_column);
          free_ast($3);
          free($1);
      }

    | IDF LBRACKET CST RBRACKET
      {
          declare_array(current_type, $1, $3, @1.first_line, @1.first_column,
                        @3.first_line, @3.first_column);
          free($1);
          free($3);
      }

    | IDF LBRACKET CST COMMA CST RBRACKET
      {
          declare_matrix(current_type, $1, $3, $5, @1.first_line, @1.first_column);
          free($1); free($3); free($5);
      }
    ;

/* -------------------------------------------------
   INSTRUCTIONS (only allowed between Begin and End)
   ------------------------------------------------- */

stmt_list
    : %empty
      {
          $$ = NULL;
      }

    | stmt_list stmt
      {
          $$ = append_statement($1, $2);
      }
    ;

stmt
    : IDF ASSIGN aexpr PVG
      {
          $$ = at(create_assignment($1, $3), @1.first_line, @1.first_column);
          check_assignment($$);
          free($1);
      }

    | IDF LBRACKET aexpr RBRACKET ASSIGN aexpr PVG
      {
          $$ = at(create_array_assignment($1, $3, $6), @1.first_line, @1.first_column);
          check_array_assignment($$);
          free($1);
      }

    | IDF LBRACKET aexpr COMMA aexpr RBRACKET ASSIGN aexpr PVG
      {
          $$ = at(create_matrix_assignment($1, $3, $5, $8), @1.first_line, @1.first_column);
          check_matrix_assignment($$);
          free($1);
      }

    | WRITE LPAREN STR COMMA IDF RPAREN PVG
      {
          $$ = at(create_write($3, $5), @3.first_line, @3.first_column);
          $$->line2 = @5.first_line;
          $$->col2  = @5.first_column;
          check_write($$);
          free($3);
          free($5);
      }

    | WRITE LPAREN STR RPAREN PVG
      {
          $$ = at(create_write($3, NULL), @1.first_line, @1.first_column);
          free($3);
      }

    | WRITE LPAREN IDF RPAREN PVG
      {
          $$ = at(create_write("%v", $3), @1.first_line, @1.first_column);
          $$->line2 = @3.first_line; $$->col2 = @3.first_column;
          check_write($$);
          free($3);
      }

    | READ LPAREN id_names RPAREN PVG
      {
          $$ = make_read_list($3, @1.first_line, @1.first_column);
          for (ASTNode *r = $$; r != NULL; r = r->next) check_read(r);
          free($3);
      }

    | WHILE LPAREN acond RPAREN block
      {
          $$ = at(create_while($3, $5), @1.first_line, @1.first_column);
      }

    | WHILE LPAREN acond RPAREN DO stmt_list END_PROG WHILE
      {
          $$ = at(create_while($3, $6), @1.first_line, @1.first_column);
      }

    | FOR IDF EQ aexpr TO aexpr DO stmt_list END_PROG FOR
      {
          $$ = at(create_for($2, $4, $6, $8), @1.first_line, @1.first_column);
          check_for($$);
          free($2);
      }

    | IF LPAREN acond RPAREN block else_part
      {
          $$ = at(create_if($3, $5, $6), @1.first_line, @1.first_column);
      }

    | IF LPAREN acond RPAREN THEN stmt_list END_PROG IF
      {
          $$ = at(create_if($3, $6, NULL), @1.first_line, @1.first_column);
      }

    | IF LPAREN acond RPAREN THEN stmt_list ELSE stmt_list END_PROG IF
      {
          $$ = at(create_if($3, $6, $8), @1.first_line, @1.first_column);
      }
    ;

block
    : LBRACE stmt_list RBRACE
      {
          $$ = $2;
      }
    ;

else_part
    : %empty
      {
          $$ = NULL;
      }

    | ELSE block
      {
          $$ = $2;
      }
    ;

/* -------------------------------------------------
   EXPRESSIONS  ( * / bind tighter than + - , parentheses allowed )
   used in declarations, assignments and conditions
   ------------------------------------------------- */

afactor
    : CST
      {
          $$ = at(constant_node('+', $1), @1.first_line, @1.first_column);
          free($1);
      }

    | PLUS CST
      {
          $$ = at(constant_node('+', $2), @1.first_line, @1.first_column);
          free($2);
      }

    | MINUS CST
      {
          $$ = at(constant_node('-', $2), @1.first_line, @1.first_column);
          free($2);
      }

    | STR
      {
          $$ = at(create_string($1), @1.first_line, @1.first_column);
          free($1);
      }

    | BOOL_TRUE
      {
          $$ = at(create_bool(1), @1.first_line, @1.first_column);
      }

    | BOOL_FALSE
      {
          $$ = at(create_bool(0), @1.first_line, @1.first_column);
      }

    | IDF
      {
          $$ = at(create_variable($1), @1.first_line, @1.first_column);
          free($1);
      }

    | IDF LBRACKET aexpr RBRACKET
      {
          $$ = at(create_array_access($1, $3), @1.first_line, @1.first_column);
          free($1);
      }

    | IDF LBRACKET aexpr COMMA aexpr RBRACKET
      {
          $$ = at(create_matrix_access($1, $3, $5), @1.first_line, @1.first_column);
          { ValueType mt; check_matrix($$, &mt); }
          free($1);
      }
    | LPAREN aexpr RPAREN
      {
          $$ = $2;
      }
    ;

aterm
    : afactor
      {
          $$ = $1;
      }

    | aterm MUL afactor
      {
          $$ = at(create_operation('*', $1, $3), @2.first_line, @2.first_column);
      }

    | aterm DIV afactor
      {
          $$ = at(create_operation('/', $1, $3), @2.first_line, @2.first_column);
      }
    ;

aexpr
    : aterm
      {
          $$ = $1;
      }

    | aexpr PLUS aterm
      {
          $$ = at(create_operation('+', $1, $3), @2.first_line, @2.first_column);
      }

    | aexpr MINUS aterm
      {
          $$ = at(create_operation('-', $1, $3), @2.first_line, @2.first_column);
      }
    ;

acond
    : aexpr GT aexpr { $$ = make_cond(COND_GT, $1, $3, @2.first_line, @2.first_column); }
    | aexpr LT aexpr { $$ = make_cond(COND_LT, $1, $3, @2.first_line, @2.first_column); }
    | aexpr GE aexpr { $$ = make_cond(COND_GE, $1, $3, @2.first_line, @2.first_column); }
    | aexpr LE aexpr { $$ = make_cond(COND_LE, $1, $3, @2.first_line, @2.first_column); }
    | aexpr EQ aexpr { $$ = make_cond(COND_EQ, $1, $3, @2.first_line, @2.first_column); }
    | aexpr NE aexpr { $$ = make_cond(COND_NE, $1, $3, @2.first_line, @2.first_column); }
    ;

%%
