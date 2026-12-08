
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

int yylex(void);
void yyerror(const char *s);

char *current_type = NULL;
%}

%union {
    char *str;
    int num;
    ASTNode *node;
}

%token <str> TYPE IDF CST OPERATION
%token CONSTENT EQUAL PVG VIRG
%token IF ELSE
%token EQ NE GE LE GT LT
%token AND OR NOT
%token LPAREN RPAREN
%token LBRACE RBRACE
%token WHILE

%type <num> expression operand condition
%type <node> aexpr aoperand acond loop_stmt loop_list loop_block loop_else

%destructor { free($$); } <str>
%destructor { free_ast($$); } <node>

%%

program
    : statement
    | program statement
    ;

statement
    : declaration
    | assignment
    | if_statement
    | while_statement
    ;

/* -------------------------------------------------
   DECLARATIONS
   ------------------------------------------------- */

declaration
    : TYPE IDF EQUAL expression PVG
      {
          if (execute_block)
              declare_variable($1, $2, $4);

          free($1);
          free($2);
      }

    | CONSTENT TYPE IDF EQUAL expression PVG
      {
          if (execute_block)
              declare_constant($2, $3, $5);

          free($2);
          free($3);
      }

    /* Multiple uninitialized variables */

    | TYPE
      {
          current_type = $1;
      }
      identifier_list PVG
      {
          free(current_type);
          current_type = NULL;
      }
    ;

identifier_list
    : IDF
      {
          if (execute_block)
              declare_variable(current_type, $1, 0);

          free($1);
      }

    | identifier_list VIRG IDF
      {
          if (execute_block)
              declare_variable(current_type, $3, 0);

          free($3);
      }
    ;

/* -------------------------------------------------
   ASSIGNMENT
   ------------------------------------------------- */

assignment
    : IDF EQUAL expression PVG
      {
          if (execute_block)
              assign_variable($1, $3);

          free($1);
      }
    ;

/* -------------------------------------------------
   EXPRESSIONS
   ------------------------------------------------- */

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
   CONDITIONS
   ------------------------------------------------- */

block
    : LBRACE program RBRACE
    ;

condition
    : expression GT expression
      {
          $$ = evaluate_condition($1, COND_GT, $3);
      }

    | expression LT expression
      {
          $$ = evaluate_condition($1, COND_LT, $3);
      }

    | expression GE expression
      {
          $$ = evaluate_condition($1, COND_GE, $3);
      }

    | expression LE expression
      {
          $$ = evaluate_condition($1, COND_LE, $3);
      }

    | expression EQ expression
      {
          $$ = evaluate_condition($1, COND_EQ, $3);
      }

    | expression NE expression
      {
          $$ = evaluate_condition($1, COND_NE, $3);
      }
    ;

else_statment
    : %empty
    | ELSE block
    ;

if_statement
    : IF LPAREN condition RPAREN
      {
          $<num>$ = execute_block;
          execute_block = $<num>$ && check_condition($3);
      }
      block
      {
          execute_block = $<num>5 && !check_condition($3);
      }
      else_statment
      {
          execute_block = $<num>5;
      }
    ;

/* -------------------------------------------------
   WHILE LOOPS
   ------------------------------------------------- */

while_statement
    : WHILE LPAREN acond RPAREN loop_block
      {
          ASTNode *loop = create_while($3, $5);

          if (execute_block)
              exec_ast(loop);

          free_ast(loop);
      }
    ;

loop_block
    : LBRACE loop_list RBRACE
      {
          $$ = $2;
      }
    ;

loop_list
    : %empty
      {
          $$ = NULL;
      }

    | loop_list loop_stmt
      {
          $$ = append_statement($1, $2);
      }
    ;

loop_stmt
    : TYPE IDF EQUAL aexpr PVG
      {
          $$ = create_declaration($1, $2, $4, 0);
          free($1);
          free($2);
      }

    | CONSTENT TYPE IDF EQUAL aexpr PVG
      {
          $$ = create_declaration($2, $3, $5, 1);
          free($2);
          free($3);
      }

    | IDF EQUAL aexpr PVG
      {
          $$ = create_assignment($1, $3);
          free($1);
      }

    | WHILE LPAREN acond RPAREN loop_block
      {
          $$ = create_while($3, $5);
      }

    | IF LPAREN acond RPAREN loop_block loop_else
      {
          $$ = create_if($3, $5, $6);
      }
    ;

loop_else
    : %empty
      {
          $$ = NULL;
      }

    | ELSE loop_block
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
    : aexpr GT aexpr
      {
          $$ = create_condition(COND_GT, $1, $3);
      }

    | aexpr LT aexpr
      {
          $$ = create_condition(COND_LT, $1, $3);
      }

    | aexpr GE aexpr
      {
          $$ = create_condition(COND_GE, $1, $3);
      }

    | aexpr LE aexpr
      {
          $$ = create_condition(COND_LE, $1, $3);
      }

    | aexpr EQ aexpr
      {
          $$ = create_condition(COND_EQ, $1, $3);
      }

    | aexpr NE aexpr
      {
          $$ = create_condition(COND_NE, $1, $3);
      }
    ;

%%

