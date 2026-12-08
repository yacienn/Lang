%option noyywrap

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int nb_ligne = 1;
%}

lettre   [a-zA-Z]
chiffre  [0-9]

entier   {chiffre}+
decimal  {chiffre}+"."{chiffre}+

IDF      {lettre}({lettre}|{chiffre})*
TYPE     (int|float|string)
CST      ({decimal}|{entier})

%%

"const"    { return CONSTENT; }
"if"       { return IF; }
"else"     { return ELSE; }
"while"    {return WHILE;}
{TYPE}     { yylval.str = strdup(yytext); return TYPE; }
{IDF}      { yylval.str = strdup(yytext); return IDF; }
{CST}      { yylval.str = strdup(yytext); return CST; }

[+\-*/]    { yylval.str = strdup(yytext); return OPERATION; }

"=="       { return EQ; }
"!="       { return NE; }
">="       { return GE; }
"<="       { return LE; }
">"        { return GT; }
"<"        { return LT; }
"&&"       { return AND; }
"||"       { return OR; }
"!"        { return NOT; }

"="        { return EQUAL; }
";"        { return PVG; }
"("        { return LPAREN; }
")"        { return RPAREN; }
"{"        { return LBRACE; }
"}"        { return RBRACE; }

"["   { return LBRACKET; }
"]"   { return RBRACKET; }
","   { return COMMA; }

[ \t\r]+   { /* ignore whitespace */ }
\n         { nb_ligne++; }

.          { printf("Lexical error at line %d: %s\n", nb_ligne, yytext);
             return yytext[0]; }

%%
