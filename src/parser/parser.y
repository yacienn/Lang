%{
#include <stdio.h>
#include <stdlib.h>
#include "expression.h"
#include "declaration.h"
#include "assignment.h"
#include "condition.h"

int yylex(void);
void yyerror(const char *s);
%}

%union {
    char *str;
    int num;
}

%token <str> TYPE IDF CST OPERATION
%token CONSTENT EQUAL PVG
%token IF ELSE
%token EQ NE GE LE GT LT
%token AND OR NOT
%token LPAREN RPAREN
%token LBRACE RBRACE
%token WHILE

%type <num> expression operand condition

%destructor { free($$); } <str>

%%

program
    : statement
    | program statement
    ;

statement
    : declaration
    | assignment
    | if_statement
    ;

/* declaration.c */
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
    ;

/* assignment.c */
assignment
    : IDF EQUAL expression PVG
      {
          if (execute_block)
          {
              assign_variable($1, $3);
          }

          free($1);
      }
    ;

/* expression.c */
operand
    : CST { $$ = operand_from_const($1); free($1); }
    | IDF { $$ = operand_from_idf($1);   free($1); }
    ;
/* ma3naha ===> operand = CONSTANT | VARIABLE*/
expression
    : operand
        { $$ = $1; }
    | operand OPERATION operand
        { $$ = compute_expression($1, $2, $3); free($2); }
    ;
    
/*------------------------------------------------------------------------------------wiiiiiiiiiiiiiiiiiiiiiiiiii */
/* condition.c */
block
    : LBRACE program RBRACE ;
  
condition
    : expression GT expression { $$ = evaluate_condition($1, COND_GT, $3); }
    | expression LT expression { $$ = evaluate_condition($1, COND_LT, $3); }
    | expression GE expression { $$ = evaluate_condition($1, COND_GE, $3); }
    | expression LE expression { $$ = evaluate_condition($1, COND_LE, $3); }
    | expression EQ expression { $$ = evaluate_condition($1, COND_EQ, $3); }
    | expression NE expression { $$ = evaluate_condition($1, COND_NE, $3); }
    ;
else_statment
    : %empty
    | ELSE block
    ;
if_statement
    : IF LPAREN condition RPAREN
      {
          $<num>$ = execute_block;                      /* save parent */
          execute_block = $<num>$ && check_condition($3);
      }
      block
      {
          execute_block = $<num>5 && !check_condition($3);
      }
      else_statment
      {
          execute_block = $<num>5;                      /* restore parent */
      }
    ;
// -----------------------LOOPS-------------------------------------
%%
