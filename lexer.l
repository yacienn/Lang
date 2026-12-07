
%option noyywrap

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int nb_ligne = 1;
%}

lettre [a-zA-Z]
chiffre [0-9]
decimal {chiffre}+"."{chiffre}+
entier {chiffre}+
operation (+|-|*|/)
identifier (int|float|string)

IDF {lettre}({lettre}|{chiffre})*
CST {chiffre}+
IDENTIFIER {identifier}
CONSTENT "const"
OPERATION operation 
EQUAL =

%%

{CONSTENT} {
    return CONSTENT;
}

{IDENTIFIER} {
    yylval.str = strdup(yytext);
    return IDENTIFIER;
}
{OPERATION}{
    yylval.str = strdup(yytext);
    return OPERATION;
}
{IDF} {
    yylval.str = strdup(yytext);
    return IDF;
}

{CST} {
    yylval.str = strdup(yytext);
    return CST;
}

{EQUAL} {
    return EQUAL;
}

; {
    return PVG;
}

[ \t]+ {
    /* Ignore spaces and tabs */
}

\n {
    nb_ligne++;
}

. {
    printf("Lexical error at line %d: %s\n",
           nb_ligne, yytext);
    return yytext[0];
}

%%
