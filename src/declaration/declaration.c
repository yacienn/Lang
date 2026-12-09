#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol.h"
#include "errors.h"
#include "semantic.h"
#include "declaration.h"

/* false (after reporting) if `name` cannot be added to the symbol table */
static int can_declare(const char *name, int line, int col)
{
    if (lookupSymbol(name) != -1) {
        sem_error(line, col, "double declaration de '%s'", name);
        return 0;
    }
    if (symbolCount >= MAX_SYMBOLS) {
        sem_error(line, col, "table des symboles pleine");
        return 0;
    }
    return 1;
}

static void declare(const char *type, const char *name, int is_const,
                    const Value *init, int line, int col)
{
    Value v;
    char text[64];

    if (!can_declare(name, line, col))
        return;

    if (init != NULL) {
        if (!convertValue(type, *init, &v)) {
            sem_error(line, col,
                      "incompatibilite de types: impossible d'initialiser %s '%s' "
                      "avec une valeur de type %s",
                      type, name, value_type_name(init->type));
            return;
        }
        if (!insertSymbol(type, name, is_const, &v, 0))
            return;
    } else {
        if (!insertSymbol(type, name, is_const, NULL, 0))
            return;
    }

    valueToString(symbols[lookupSymbol(name)].value, text, sizeof text);
    printf("%s declaration correct! Value = %s\n",
           is_const ? "Constant" : "Variable", text);
}

void declare_variable(const char *type, const char *name, const Value *init, int line, int col)
{
    declare(type, name, 0, init, line, col);
}

void declare_constant(const char *type, const char *name, const Value *init, int line, int col)
{
    declare(type, name, 1, init, line, col);
}

void declare_from_expr(const char *type, const char *name, const ASTNode *expr,
                       int is_const, int line, int col)
{
    ValueType et;
    Value v;

    if (!check_expr(expr, &et)) {        /* error already reported once */
        /* still record the name so later uses do not report "non declaree" */
        if (lookupSymbol(name) == -1 && symbolCount < MAX_SYMBOLS)
            insertSymbol(type, name, is_const, NULL, 0);
        else if (lookupSymbol(name) != -1)
            sem_error(line, col, "double declaration de '%s'", name);
        return;
    }

    eval_static = 1;                     /* a failing evaluation is a semantic error here */
    v = eval_ast(expr);
    eval_static = 0;

    if (rt_failed) {                     /* reported by rt_error */
        rt_failed = 0;
        if (lookupSymbol(name) == -1 && symbolCount < MAX_SYMBOLS)
            insertSymbol(type, name, is_const, NULL, 0);
        return;
    }

    declare(type, name, is_const, &v, line, col);
}

void declare_array(const char *type, const char *name, const char *size_text,
                   int line, int col, int size_line, int size_col)
{
    int size;
    ValueType t;

    if (!can_declare(name, line, col))
        return;

    if (!type_from_name(type, &t) || (t != VT_INT && t != VT_FLOAT)) {
        sem_error(line, col, "le tableau '%s' doit etre de type int ou float", name);
        return;
    }

    if (strchr(size_text, '.') != NULL) {
        sem_error(size_line, size_col,
                  "la taille du tableau '%s' doit etre une constante entiere", name);
        return;
    }

    size = atoi(size_text);
    if (size <= 0) {
        sem_error(size_line, size_col,
                  "la taille du tableau '%s' doit etre strictement positive (%d)", name, size);
        return;
    }

    if (insertSymbol(type, name, false, NULL, size))
        printf("Array declaration correct! %s %s[%d]\n", type, name, size);
}

void declare_matrix(const char *type, const char *name, const char *rows_text,
                    const char *cols_text, int line, int col)
{
    int rows = atoi(rows_text), cols = atoi(cols_text);
    ValueType t;
    if (!can_declare(name, line, col)) return;
    if (!type_from_name(type, &t) || (t != VT_INT && t != VT_FLOAT)) {
        sem_error(line, col, "la matrice '%s' doit etre de type int ou float", name);
        return;
    }
    if (rows <= 0 || cols <= 0 || rows > 100000 / cols) {
        sem_error(line, col, "dimensions invalides pour la matrice '%s'", name);
        return;
    }
    if (insertSymbol(type, name, false, NULL, rows * cols)) {
        int i = lookupSymbol(name);
        symbols[i].rows = rows;
        symbols[i].cols = cols;
        printf("Matrix declaration correct! %s %s[%d,%d]\n", type, name, rows, cols);
    }
}
