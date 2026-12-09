#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol.h"
#include "operations.h"
#include "expression.h"
#include "errors.h"

Value operand_from_const(const char *text, int negative)
{
    if (strchr(text, '.') != NULL) {
        double f = atof(text);
        return make_float(negative ? -f : f);
    } else {
        int i = atoi(text);
        return make_int(negative ? -i : i);
    }
}

Value operand_from_idf(const char *name, int line, int col)
{
    int index = lookupSymbol(name);

    if (index == -1 || symbols[index].size > 0) {       /* defensive: checked at parse time */
        rt_error(line, col, "variable '%s' invalide", name);
        return make_int(0);
    }
    return symbols[index].value;
}

Value operand_from_array(const char *name, Value idxv, int line, int col)
{
    int index = lookupSymbol(name);

    if (index == -1 || symbols[index].size == 0 || symbols[index].rows > 0 || idxv.type != VT_INT) {
        rt_error(line, col, "acces invalide au tableau '%s'", name);
        return make_int(0);
    }
    if (idxv.i < 0 || idxv.i >= symbols[index].size) {
        rt_error(line, col, "index %d hors limites pour le tableau '%s' (taille %d)",
                 idxv.i, name, symbols[index].size);
        return make_int(0);
    }
    return symbols[index].cells[idxv.i];
}

Value operand_from_matrix(const char *name, Value row, Value column, int line, int col)
{
    int index = lookupSymbol(name);
    if (index < 0 || symbols[index].rows <= 0 || row.type != VT_INT || column.type != VT_INT) {
        rt_error(line, col, "acces invalide a la matrice '%s'", name);
        return make_int(0);
    }
    if (row.i < 0 || row.i >= symbols[index].rows || column.i < 0 || column.i >= symbols[index].cols) {
        rt_error(line, col, "indices (%d,%d) hors limites pour la matrice '%s'", row.i, column.i, name);
        return make_int(0);
    }
    return symbols[index].cells[row.i * symbols[index].cols + column.i];
}

static int is_number(Value v)
{
    return v.type == VT_INT || v.type == VT_FLOAT;
}

static double as_double(Value v)
{
    return (v.type == VT_INT) ? (double)v.i : v.f;
}

Value compute_expression(Value x, char op, Value y, int line, int col)
{
    if (!is_number(x) || !is_number(y)) {               /* defensive: checked at parse time */
        rt_error(line, col, "operandes non numeriques pour '%c'", op);
        return make_int(0);
    }

    /* int (op) int -> int */
    if (x.type == VT_INT && y.type == VT_INT) {
        switch (op) {
            case '+': return make_int(addOP(x.i, y.i));
            case '-': return make_int(subOP(x.i, y.i));
            case '*': return make_int(mulOP(x.i, y.i));
            case '/':
                if (y.i == 0) {
                    rt_error(line, col, "division par zero");
                    return make_int(0);
                }
                return make_int(divOP(x.i, y.i));
        }
    }
    /* anything with a float -> float */
    else {
        double a = as_double(x);
        double b = as_double(y);

        switch (op) {
            case '+': return make_float(a + b);
            case '-': return make_float(a - b);
            case '*': return make_float(a * b);
            case '/':
                if (b == 0.0) {
                    rt_error(line, col, "division par zero");
                    return make_int(0);
                }
                return make_float(a / b);
        }
    }

    rt_error(line, col, "operateur inconnu");
    return make_int(0);
}
