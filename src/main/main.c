#include <stdio.h>
#include <string.h>
#include "symbol.h"
#include "errors.h"
#include "ast.h"
#include "parser.tab.h"      /* yylloc */

extern int lex_errors;       /* defined in lexer.l */
extern FILE *yyin;
int yyparse(void);

int check_only = 0;          /* --check : analyse only, never execute */

/* The lookahead token is the one the parser could not accept: yylloc is its position. */
void yyerror(const char *s)
{
    (void)s;
    printf("erreur syntaxique a la ligne %d et a la colonne %d\n",
           yylloc.first_line, yylloc.first_column);
}

int main(int argc, char **argv)
{
    int status;
    const char *file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--check") == 0 || strcmp(argv[i], "-c") == 0)
            check_only = 1;
        else
            file = argv[i];
    }

    if (file != NULL) {
        yyin = fopen(file, "r");
        if (yyin == NULL) {
            perror(file);
            return 1;
        }
    } else {
        printf("Enter your code:\n");
    }

    status = yyparse();
    displaySymbolTable();

    if (status == 0 && lex_errors == 0 && sem_errors == 0 && !rt_failed)
        printf("Compilation finished.\n");
    else
        printf("Compilation failed.\n");

    return (status == 0 && lex_errors == 0 && sem_errors == 0 && !rt_failed) ? 0 : 1;
}
