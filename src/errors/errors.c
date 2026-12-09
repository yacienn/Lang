#include <stdio.h>
#include <stdarg.h>
#include "errors.h"

int sem_errors = 0;
int struct_errors = 0;
int rt_failed = 0;
int eval_static = 0;

static void report(const char *label, int line, int col, const char *fmt, va_list ap)
{
    char msg[256];

    vsnprintf(msg, sizeof msg, fmt, ap);
    printf("erreur %s %s a la ligne %d et a la colonne %d\n", label, msg, line, col);
}

void sem_error(int line, int col, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    report("semantique", line, col, fmt, ap);
    va_end(ap);
    sem_errors++;
}

void rt_error(int line, int col, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    if (eval_static) {
        report("semantique", line, col, fmt, ap);
        sem_errors++;
    } else {
        report("d'execution", line, col, fmt, ap);
    }
    va_end(ap);

    rt_failed = 1;      /* stops evaluation: the error is printed only once */
}

void struct_error(int line, int col, const char *msg)
{
    printf("erreur syntaxique a la ligne %d et a la colonne %d : %s\n", line, col, msg);
    struct_errors++;
}
