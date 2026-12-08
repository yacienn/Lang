#include <stdio.h>
#include "symbol.h"

extern int nb_ligne;   /* defined in lexer.l */
extern int lex_errors; /* defined in lexer.l */
extern FILE *yyin;
int yyparse(void);

void yyerror(const char *s)
{
    printf("Syntax Error at line %d: %s\n", nb_ligne, s);
}

int main(int argc, char **argv)
{
    int status;

    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (yyin == NULL) {
            perror(argv[1]);
            return 1;
        }
    } else {
        printf("Enter your code:\n");
    }

    status = yyparse();
    displaySymbolTable();

    if (status == 0 && lex_errors == 0)
        printf("Compilation finished.\n");
    else
        printf("Compilation failed.\n");

    return status;
}
