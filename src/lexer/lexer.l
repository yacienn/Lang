%option noyywrap

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int nb_ligne = 1;
int lex_errors = 0;

/* identifier rules: '_' allowed inside, but never "__" and never at the end */
static int valid_idf(const char *s)
{
    size_t n = strlen(s);
    if (s[n - 1] == '_')
        return 0;
    return strstr(s, "__") == NULL;
}
%}

lettre   [a-zA-Z]
chiffre  [0-9]

entier   {chiffre}+
decimal  {chiffre}+"."{chiffre}+

IDF      {lettre}({lettre}|{chiffre}|_)*
TYPE     (int|float|string|bool)
CST      ({decimal}|{entier})

%%

"Begin"|"Bigin" { return BEGIN_PROG; }
"End"      { return END_PROG; }
"const"    { return CONSTENT; }
"if"       { return IF; }
"else"     { return ELSE; }
"while"    { return WHILE; }
{TYPE}     { yylval.str = strdup(yytext); return TYPE; }

{IDF}      {
               if (!valid_idf(yytext)) {
                   printf("Lexical error at line %d: invalid identifier '%s' "
                          "(no \"__\" and no '_' at the end)\n", nb_ligne, yytext);
                   lex_errors++;
               }
               yylval.str = strdup(yytext);
               return IDF;
           }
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
"["        { return LBRACKET; }
"]"        { return RBRACKET; }
","        { return COMMA; }

[ \t\r]+   { /* ignore whitespace */ }
\n         { nb_ligne++; }

.          { printf("Lexical error at line %d: %s\n", nb_ligne, yytext);
             lex_errors++; }

%%
