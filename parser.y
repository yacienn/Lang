
%{
#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"
#include "operations.h"

int yylex(void);
void yyerror(const char *s);

extern int nb_ligne;
%}

%union {
    char *str;
}

%token <str> IDENTIFIER IDF CST OPERATION
%token CONSTENT EQUAL PVG

%destructor { free($$); } <str>

%%

program:
      statement
    | program statement
    ;

statement:
      declaration
    | assignment
    | affectation
    ;

declaration:
      IDENTIFIER IDF EQUAL CST PVG
      {
          if (insertSymbol($1, $2, false))
              printf("Variable declaration correct!\n");

          free($1);
          free($2);
          free($4);
      }

    | CONSTENT IDENTIFIER IDF EQUAL CST PVG
      {
          if (insertSymbol($2, $3, true))
              printf("Constant declaration correct!\n");

          free($2);
          free($3);
          free($5);
      }
    ;

assignment:
      IDF EQUAL CST PVG
      {
          int index = lookupSymbol($1);

          if (index == -1) {
              printf("Error: Variable %s is not declared!\n", $1);
          }
          else if (symbols[index].constant) {
              printf("Error: Cannot modify constant %s!\n", $1);
          }
          else {
              printf("Assignment correct!\n");
          }

          free($1);
          free($3);
      }
    ;

affectation:
    IDENTIFIER IDF EQUAL IDF OPERATION IDF PVG
    {
        int destination = lookupSymbol($2);
        int index1 = lookupSymbol($4);
        int index2 = lookupSymbol($6);

        // Check destination variable
        if (destination == -1) {
            printf("Error: Variable %s is not declared!\n", $2);
        }
        else if (symbols[destination].constant) {
            printf("Error: Cannot modify constant %s!\n", $2);
        }

        // Check operands
        if (index1 == -1) {
            printf("Error: Variable %s is not declared!\n", $4);
        }

        if (index2 == -1) {
            printf("Error: Variable %s is not declared!\n", $6);
        }

        // Execute operation only if all variables are valid
        if (destination != -1 &&
            index1 != -1 &&
            index2 != -1 &&
            !symbols[destination].constant) {

            int x = atoi(symbols[index1].type);
            int y = atoi(symbols[index2].type);

            int result = 0;

            switch ($5[0]) {

                case '+':
                    result = addOP(x, y);
                    break;

                case '-':
                    result = subOP(x, y);
                    break;

                case '*':
                    result = mulOP(x, y);
                    break;

                case '/':
                    result = divOP(x, y);
                    break;

                default:
                    printf("Error: Unknown operation!\n");
                    break;
            }

            printf("Result = %d\n", result);
        }

        free($1);
        free($2);
        free($4);
        free($5);
        free($6);
    }
    ;
%%

void yyerror(const char *s)
{
    printf("Syntax error at line %d: %s\n", nb_ligne, s);
}

int main(void)
{
    printf("Enter your code:\n");

    yyparse();

    displaySymbolTable();

    return 0;
}
