#ifndef ERRORS_H
#define ERRORS_H

extern int sem_errors;    /* semantic errors found while parsing            */
extern int struct_errors; /* missing import / missing Begin                  */
extern int rt_failed;     /* set when an evaluation error occurred          */
extern int eval_static;   /* 1 while a declaration initialiser is evaluated
                             at parse time (errors then count as semantic)  */

/* erreur semantique <msg> a la ligne L et a la colonne C */
void sem_error(int line, int col, const char *fmt, ...);

/* erreur syntaxique a la ligne L et a la colonne C : <msg>   (program structure) */
void struct_error(int line, int col, const char *msg);

/* erreur d'execution <msg> a la ligne L et a la colonne C
   (only for what cannot be known before running, e.g. a[i] with i variable) */
void rt_error(int line, int col, const char *fmt, ...);

#endif
