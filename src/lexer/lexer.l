
%option noyywrap

%x COMMENT

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int nb_ligne = 1;       /* current line   (1-based) */
int col = 1;            /* current column (1-based) */
int lex_errors = 0;

static int comment_line, comment_col;   /* where the unclosed comment started */

/* Position of the token being matched, read by the parser (@n) and by yyerror. */
#define YY_USER_ACTION                              \
    yylloc.first_line   = nb_ligne;                 \
    yylloc.first_column = col;                      \
    yylloc.last_line    = nb_ligne;                 \
    yylloc.last_column  = col + yyleng - 1;         \
    col += yyleng;

#define MAX_IDF 16

/* Identifier rules:
     - at most 16 characters (checked first)
     - starts with an UPPERCASE letter   (compile with -DIDF_ANY_START to accept any letter)
     - '_' allowed inside, but never "__" and never at the end */
static int valid_idf(const char *s)
{
    size_t n = strlen(s);

#ifndef IDF_ANY_START
    if (!(s[0] >= 'A' && s[0] <= 'Z'))
        return 0;
#endif

    if (s[n - 1] == '_')
        return 0;

    return strstr(s, "__") == NULL;
}

static void lex_error(int line, int column)
{
    printf("erreur lexicale a la ligne %d et a la colonne %d\n", line, column);
    lex_errors++;
}

static char *unquote(size_t open_bytes, size_t close_bytes)
{
    size_t n = (size_t)yyleng - open_bytes - close_bytes;
    char *s = malloc(n + 1);
    if (!s) return NULL;
    memcpy(s, yytext + open_bytes, n);
    s[n] = '\0';
    return s;
}
%}

lettre   [a-zA-Z]
chiffre  [0-9]

entier   {chiffre}+
decimal  {chiffre}+"."{chiffre}+

IDF      {lettre}({lettre}|{chiffre}|_)*
TYPE     (int|integer|float|real|string|bool|boolean)
CST      ({decimal}|{entier})

%%

"Begin"|"BEGIN"|"begin" { return BEGIN_PROG; }
"End"|"END"|"end" { return END_PROG; }
"const"          { return CONSTENT; }
"Algorithme"|"Algorith"|"Algorithm" { return ALGORITHM; }
"Var"|"var"      { return VAR; }
"if"             { return IF; }
"then"|"Then"    { return THEN; }
"else"           { return ELSE; }
"while"          { return WHILE; }
"for"|"For"      { return FOR; }
"to"|"To"        { return TO; }
"do"|"Do"        { return DO; }
"Import"         { return IMPORT; }
"BIBSI.io"       { return LIBRARY; }
"write"|"Write"  { return WRITE; }
"read"|"Read"    { return READ; }
"true"|"TRUE"    { return BOOL_TRUE; }
"false"|"FALSE"  { return BOOL_FALSE; }

\"[^\"\n]*\"|\'[^\'\n]*\' {
    yylval.str = unquote(1, 1);
    return STR;
}

“[^”\n]*”|‘[^’\n]*’ {
    yylval.str = unquote(3, 3);
    return STR;
}

{TYPE} {
    yylval.str = strdup(yytext);
    return TYPE;
}

{IDF} {
    if (yyleng > MAX_IDF) {
        printf("erreur lexicale idf exceeds %d characters a la ligne %d\n", MAX_IDF, nb_ligne);
        lex_errors++;
    } else if (!valid_idf(yytext)) {
        lex_error(yylloc.first_line, yylloc.first_column);
    }
    yylval.str = strdup(yytext);
    return IDF;
}

{CST} {
    yylval.str = strdup(yytext);
    return CST;
}

"+" { return PLUS; }
"-" { return MINUS; }
"*" { return MUL; }
"/" { return DIV; }

"==" { return EQ; }
"="  { return EQ; }
"!=" { return NE; }
">=" { return GE; }
"<=" { return LE; }
">"  { return GT; }
"<"  { return LT; }

"&&" { return AND; }
"||" { return OR; }
"!"  { return NOT; }

"<-"  { return ASSIGN; }
"←"   { return ASSIGN; }
":="  { return ASSIGN; }

";"  { return PVG; }
"("  { return LPAREN; }
")"  { return RPAREN; }
"{"  { return LBRACE; }
"}"  { return RBRACE; }
"["  { return LBRACKET; }
"]"  { return RBRACKET; }
","  { return COMMA; }
":"  { return COLON; }
"."  { return DOT; }

"//".* { }

"/*" { comment_line = yylloc.first_line; comment_col = yylloc.first_column; BEGIN(COMMENT); }
<COMMENT>"*/" { BEGIN(INITIAL); }
<COMMENT>\n { nb_ligne++; col = 1; }
<COMMENT>. { }
<COMMENT><<EOF>> {
    lex_error(comment_line, comment_col);       /* unclosed comment: where it started */
    BEGIN(INITIAL);
    yylloc.first_line = yylloc.last_line = nb_ligne;
    yylloc.first_column = yylloc.last_column = col;
    return 0;
}

[ \t\r]+ { }

\n { nb_ligne++; col = 1; }

<INITIAL><<EOF>> {
    yylloc.first_line = yylloc.last_line = nb_ligne;      /* for "syntax error at end of file" */
    yylloc.first_column = yylloc.last_column = col;
    yyterminate();
}

. { lex_error(yylloc.first_line, yylloc.first_column); }

%%

/* Back to the start of a new source file (line 1, column 1, no error). */
void lexer_reset(void)
{
    nb_ligne = 1;
    col = 1;
    lex_errors = 0;
    BEGIN(INITIAL);
}
