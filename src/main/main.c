#include <stdio.h>
#include "symbol.h"

extern int nb_ligne;   /* defined in lexer.l */
int yyparse(void);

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
