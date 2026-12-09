#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <ctype.h>
#include "symbol.h"
#include "errors.h"
#include "ast.h"
#include "parser.tab.h"      /* yylloc */

extern int lex_errors;       /* defined in lexer.l */
extern FILE *yyin;
int yyparse(void);
void yyrestart(FILE *f);
typedef struct yy_buffer_state *YY_BUFFER_STATE;
YY_BUFFER_STATE yy_scan_string(const char *str);
void yy_delete_buffer(YY_BUFFER_STATE buffer);
void lexer_reset(void);

int check_only = 0;          /* --check : analyse only, never execute */

/* The lookahead token is the one the parser could not accept: yylloc is its position. */
void yyerror(const char *s)
{
    (void)s;
    printf("erreur syntaxique a la ligne %d et a la colonne %d\n",
           yylloc.first_line, yylloc.first_column);
}

/* nothing may leak from the previous compilation */
static void reset_state(void)
{
    lexer_reset();
    resetSymbolTable();
    sem_errors = 0;
    rt_failed = 0;
    eval_static = 0;
}

static int finish(int status)
{
    int ok;

    displaySymbolTable();

    ok = (status == 0 && lex_errors == 0 && sem_errors == 0 && !rt_failed);
    printf(ok ? "Compilation finished.\n" : "Compilation failed.\n");
    return ok;
}

/* Compiles one file from a clean state. Returns 1 on success. */
static int compile_file(const char *path)
{
    FILE *f = fopen(path, "r");
    int status;

    if (f == NULL) {
        perror(path);
        return 0;
    }

    reset_state();
    yyrestart(f);
    status = yyparse();
    fclose(f);
    yyin = stdin;                 /* never leave yyin on a closed file */

    return finish(status);
}

/* Compiles code typed or pasted in the console (line 1 = first typed line). */
static int compile_text(const char *code)
{
    YY_BUFFER_STATE buf;
    int status;

    reset_state();
    buf = yy_scan_string(code);
    status = yyparse();
    yy_delete_buffer(buf);
    yyin = stdin;

    return finish(status);
}

/* removes spaces, the newline and the quotes added by drag and drop */
static void clean_path(char *s)
{
    size_t n = strlen(s);
    char *start = s;

    while (n > 0 && isspace((unsigned char)s[n - 1]))
        s[--n] = '\0';
    while (*start && isspace((unsigned char)*start))
        start++;

    n = strlen(start);
    if (n >= 2 && start[0] == '"' && start[n - 1] == '"') {
        start[n - 1] = '\0';
        start++;
    }
    memmove(s, start, strlen(start) + 1);
}

/* A line is a file name when the file exists, or when it clearly looks like a
   path (ends in .txt, contains a folder separator...) and not like code.
   Everything else is the first line of a program the user is writing. */
static int is_file_name(const char *s)
{
    FILE *f = fopen(s, "r");
    size_t n = strlen(s);

    if (f != NULL) {
        fclose(f);
        return 1;
    }

    if (strchr(s, ';') || strchr(s, ' ') || strchr(s, '{'))
        return 0;

    return strchr(s, '\\') || strchr(s, '/') ||
           (n > 4 && strcasecmp(s + n - 4, ".txt") == 0);
}

static int is_end_line(const char *s)
{
    return strcasecmp(s, "End") == 0;
}

/* appends a line to the growing source buffer */
static void append_line(char **buf, size_t *len, size_t *cap, const char *line)
{
    size_t n = strlen(line);

    if (*len + n + 2 > *cap) {
        *cap = (*len + n + 2) * 2;
        *buf = realloc(*buf, *cap);
    }
    memcpy(*buf + *len, line, n);
    *len += n;
    (*buf)[(*len)++] = '\n';
    (*buf)[*len] = '\0';
}

int main(int argc, char **argv)
{
    char line[1024], raw[1024];
    int last_ok = 1;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--check") == 0 || strcmp(argv[i], "-c") == 0)
            check_only = 1;
        else
            last_ok = compile_file(argv[i]);   /* file given on the command line / dropped on the .exe */
    }

    /* The program stays open until the user types exit (or closes the window). */
    printf("\nLangSI2026 compiler - Enter your code:\n"
           "  - write your program line by line; it is compiled when you enter End\n"
           "  - 'exit' quits\n");

    for (;;) {
        printf("\n> ");
        fflush(stdout);

        if (fgets(raw, sizeof raw, stdin) == NULL)        /* Ctrl+Z / Ctrl+D */
            break;

        strcpy(line, raw);
        clean_path(line);

        if (line[0] == '\0')
            continue;
        if (strcmp(line, "exit") == 0 || strcmp(line, "quit") == 0)
            break;

        if (!is_file_name(line)) {
            char *code = NULL;
            size_t len = 0, cap = 0;
            int quit = 0, cancelled = 0;

            strcpy(line, raw);
            line[strcspn(line, "\r\n")] = '\0';
            append_line(&code, &len, &cap, line);
            clean_path(line);

            while (!is_end_line(line) && strcmp(line, "run") != 0) {
                printf("... ");
                fflush(stdout);

                if (fgets(raw, sizeof raw, stdin) == NULL) { quit = 1; break; }

                strcpy(line, raw);
                clean_path(line);

                if (strcmp(line, "exit") == 0 || strcmp(line, "quit") == 0) { quit = 1; break; }
                if (strcmp(line, "cancel") == 0) { cancelled = 1; break; }

                strcpy(line, raw);
                line[strcspn(line, "\r\n")] = '\0';
                clean_path(line);
                if (strcmp(line, "run") == 0)
                    break;
                strcpy(line, raw);
                line[strcspn(line, "\r\n")] = '\0';
                append_line(&code, &len, &cap, line);
                clean_path(line);
            }

            if (!quit && !cancelled)
                last_ok = compile_text(code);
            else if (cancelled)
                printf("program dropped\n");

            free(code);
            if (quit)
                break;
        } else {
            last_ok = compile_file(line);
        }
    }

    return last_ok ? 0 : 1;
}
