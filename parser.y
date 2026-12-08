
%{
#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"
#include "operations.h"

int yylex(void);
void yyerror(const char *s);

extern int nb_ligne;

int expression_valid = 1;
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

%type <num> expression operand

%destructor { free($$); } <str>

%%

program:
      statement
    | program statement
    ;

statement:
      declaration
    | assignment
    ;

declaration:

      TYPE IDF EQUAL expression PVG
      {
          int value = $4;

          if (expression_valid) {
              if (insertSymbol($1, $2, false, &value)) {
                  printf("Variable declaration correct! Value = %d\n",
                         value);
              }
          }

          expression_valid = 1;

          free($1);
          free($2);
      }

    | CONSTENT TYPE IDF EQUAL expression PVG
      {
          int value = $5;

          if (expression_valid) {
              if (insertSymbol($2, $3, true, &value)) {
                  printf("Constant declaration correct! Value = %d\n",
                         value);
              }
          }

          expression_valid = 1;

          free($2);
          free($3);
      }
    ;

assignment:

      IDF EQUAL expression PVG
      {
          int index = lookupSymbol($1);

          if (index == -1) {
              printf("Semantic Error: Variable '%s' is not declared!\n",
                     $1);
          }
          else if (symbols[index].constant) {
              printf("Semantic Error: Cannot modify constant '%s'!\n",
                     $1);
          }
          else if (expression_valid) {
              symbols[index].value = $3;

              printf("Assignment correct! New value = %d\n", $3);
          }

          expression_valid = 1;

          free($1);
      }
    ;

operand:

      CST
      {
          $$ = atoi($1);
          free($1);
      }

    | IDF
      {
          int index = lookupSymbol($1);

          if (index == -1) {
              printf("Semantic Error: Variable '%s' is not declared!\n",
                     $1);

              expression_valid = 0;
              $$ = 0;
          }
          else {
              $$ = symbols[index].value;
          }

          free($1);
      }
    ;

expression:

      operand
      {
          $$ = $1;
      }

    | operand OPERATION operand
      {
          int x = $1;
          int y = $3;

          $$ = 0;

          switch ($2[0]) {

              case '+':
                  $$ = addOP(x, y);
                  break;

              case '-':
                  $$ = subOP(x, y);
                  break;

              case '*':
                  $$ = mulOP(x, y);
                  break;

              case '/':
                  if (y == 0) {
                      printf("Semantic Error: Division by zero!\n");
                      expression_valid = 0;
                  }
                  else {
                      $$ = divOP(x, y);
                  }
                  break;

              default:
                  printf("Semantic Error: Unknown operator!\n");
                  expression_valid = 0;
                  break;
          }

          free($2);
      }
    ;

%%

void yyerror(const char *s)
{
    printf("Syntax Error at line %d: %s\n", nb_ligne, s);
}

int main(void)
{
    printf("Enter your code:\n");

    yyparse();

    displaySymbolTable();

    return 0;
}
