
%code requires {
#include "ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "expression.h"
#include "declaration.h"
#include "assignment.h"
#include "condition.h"

extern int lex_errors;

int yylex(void);
void yyerror(const char *s);

static char *current_type = NULL;
%}

%union {
    char *str;
    int num;
    ASTNode *node;
}

%token <str> TYPE IDF CST OPERATION
%token CONSTENT EQUAL PVG COMMA
%token BEGIN_PROG END_PROG
%token IF ELSE WHILE
%token EQ NE GE LE GT LT
%token AND OR NOT
%token LPAREN RPAREN
%token LBRACE RBRACE
%token LBRACKET RBRACKET

%type <num>  expression operand
%type <node> stmt_list stmt block else_part aexpr aoperand acond

%destructor { free($$); } <str>
%destructor { free_ast($$); } <node>

%%

/* -------------------------------------------------
   PROGRAM :  declarations  Begin  instructions  End
   ------------------------------------------------- */

program
    : declarations BEGIN_PROG stmt_list END_PROG
      {
          if (lex_errors == 0)
              exec_ast($3);
          free_ast($3);
      }
    ;

/* -------------------------------------------------
   DECLARATIONS (only allowed before Begin)
   ------------------------------------------------- */

declarations
    : %empty
    | declarations declaration
    ;

declaration
    : TYPE { current_type = $1; } decl_list PVG
      {
          free(current_type);
          current_type = NULL;
      }

    | CONSTENT TYPE IDF EQUAL expression PVG
      {
          declare_constant($2, $3, $5);
          free($2);
          free($3);
      }
    ;

decl_list
    : decl_item
    | decl_list COMMA decl_item
    ;

decl_item
    : IDF
      {
          declare_variable(current_type, $1, 0);
          free($1);
      }

    | IDF EQUAL expression
      {
          declare_variable(current_type, $1, $3);
          free($1);
      }

    | IDF LBRACKET CST RBRACKET
      {
          declare_array(current_type, $1, $3);
          free($1);
          free($3);
      }
    ;

/* declaration-time expressions (constants / already declared names) */

operand
    : CST
      {
          $$ = operand_from_const($1);
          free($1);
      }

    | IDF
      {
          $$ = operand_from_idf($1);
          free($1);
      }
    ;

expression
    : operand
      {
          $$ = $1;
      }

    | operand OPERATION operand
      {
          $$ = compute_expression($1, $2, $3);
          free($2);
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
    : IDF EQUAL aexpr PVG
      {
          $$ = create_assignment($1, $3);
          free($1);
      }

    | IDF LBRACKET aexpr RBRACKET EQUAL aexpr PVG
      {
          $$ = create_array_assignment($1, $3, $6);
          free($1);
      }

    | WHILE LPAREN acond RPAREN block
      {
          $$ = create_while($3, $5);
      }

    | IF LPAREN acond RPAREN block else_part
      {
          $$ = create_if($3, $5, $6);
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
   AST EXPRESSIONS
   ------------------------------------------------- */

aoperand
    : CST
      {
          $$ = create_number(operand_from_const($1));
          free($1);
      }

    | IDF
      {
          $$ = create_variable($1);
          free($1);
      }

    | IDF LBRACKET aexpr RBRACKET
      {
          $$ = create_array_access($1, $3);
          free($1);
      }
    ;

aexpr
    : aoperand
      {
          $$ = $1;
      }

    | aoperand OPERATION aoperand
      {
          $$ = create_operation($2[0], $1, $3);
          free($2);
      }
    ;

acond
    : aexpr GT aexpr { $$ = create_condition(COND_GT, $1, $3); }
    | aexpr LT aexpr { $$ = create_condition(COND_LT, $1, $3); }
    | aexpr GE aexpr { $$ = create_condition(COND_GE, $1, $3); }
    | aexpr LE aexpr { $$ = create_condition(COND_LE, $1, $3); }
    | aexpr EQ aexpr { $$ = create_condition(COND_EQ, $1, $3); }
    | aexpr NE aexpr { $$ = create_condition(COND_NE, $1, $3); }
    ;

%%
