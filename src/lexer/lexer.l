
%option noyywrap

%x COMMENT

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int nb_ligne = 1;
int lex_errors = 0;

/* Identifier rules: '_' allowed inside, but never "__" or at the end */
static int valid_idf(const char *s)
{
    size_t n = strlen(s);

    if (n == 0)
        return 0;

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

/* ==========================================
   KEYWORDS
   ========================================== */

"Begin"|"Bigin"  { return BEGIN_PROG; }
"End"            { return END_PROG; }
"const"          { return CONSTENT; }
"if"             { return IF; }
"else"           { return ELSE; }
"while"          { return WHILE; }

/* ==========================================
   TYPES
   ========================================== */

{TYPE} {
    yylval.str = strdup(yytext);
    return TYPE;
}

/* ==========================================
   IDENTIFIERS
   ========================================== */

{IDF} {
    if (!valid_idf(yytext)) {
        printf("Lexical error at line %d: invalid identifier '%s' "
               "(no \"__\" and no '_' at the end)\n",
               nb_ligne, yytext);

        lex_errors++;
    }

    yylval.str = strdup(yytext);
    return IDF;
}

/* ==========================================
   CONSTANTS
   ========================================== */

{CST} {
    yylval.str = strdup(yytext);
    return CST;
}

/* ==========================================
   ARITHMETIC OPERATORS
   ========================================== */

[+\-*/] {
    yylval.str = strdup(yytext);
    return OPERATION;
}

/* ==========================================
   COMPARISON OPERATORS
   ========================================== */

"==" { return EQ; }
"!=" { return NE; }
">=" { return GE; }
"<=" { return LE; }
">"  { return GT; }
"<"  { return LT; }

/* ==========================================
   LOGICAL OPERATORS
   ========================================== */

"&&" { return AND; }
"||" { return OR; }
"!"  { return NOT; }

/* ==========================================
   ASSIGNMENT AND PUNCTUATION
   ========================================== */

"="  { return EQUAL; }
";"  { return PVG; }
"("  { return LPAREN; }
")"  { return RPAREN; }
"{"  { return LBRACE; }
"}"  { return RBRACE; }
"["  { return LBRACKET; }
"]"  { return RBRACKET; }
","  { return COMMA; }

/* ==========================================
   COMMENTS
   ========================================== */

/* Single-line comment */
"//".* {
    /* Ignore comment */
}

/* Start multiline comment */
"/*" {
    BEGIN(COMMENT);
}

/* End multiline comment */
<COMMENT>"*/" {
    BEGIN(INITIAL);
}

/* Count lines inside multiline comments */
<COMMENT>\n {
    nb_ligne++;
}

/* Ignore multiline comment content */
<COMMENT>. {
    /* Ignore */
}

/* Detect unclosed multiline comment */
<COMMENT><<EOF>> {
    printf("Lexical error at line %d: unclosed multiline comment\n",
           nb_ligne);

    lex_errors++;

    BEGIN(INITIAL);
    return 0;
}

/* ==========================================
   WHITESPACE AND NEWLINES
   ========================================== */

[ \t\r]+ {
    /* Ignore whitespace */
}

\n {
    nb_ligne++;
}

/* ==========================================
   UNKNOWN CHARACTERS
   ========================================== */

. {
    printf("Lexical error at line %d: %s\n",
           nb_ligne, yytext);

    lex_errors++;
}

%%
