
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

entier {chiffre}+
decimal {chiffre}+"."{chiffre}+

operation [+\-*/]

IDF {lettre}({lettre}|{chiffre})*
TYPE (int|float|string)

CST ({decimal}|{entier})

CONSTENT "const"
OPERATION {operation}
EQUAL "="

%%

{CONSTENT} {
    return CONSTENT;
}

{TYPE} {
    yylval.str = strdup(yytext);
    return TYPE;
}

{OPERATION} {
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

";" {
    return PVG;
}
"if"       { return IF; }
"else"     { return ELSE; }

"=="       { return EQ; }
"!="       { return NE; }
">="       { return GE; }
"<="       { return LE; }
">"        { return GT; }
"<"        { return LT; }

"&&"       { return AND; }
"||"       { return OR; }
"!"        { return NOT; }
[ \t\r]+ {
    /* Ignore whitespace */
}

\n {
    nb_ligne++;
}

. {
    printf("Lexical error at line %d: %s\n", nb_ligne, yytext);
    return yytext[0];
}

%%
