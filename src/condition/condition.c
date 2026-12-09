#include <stdio.h>
#include <string.h>
#include "condition.h"
#include "errors.h"
#include "symbol.h"

static int cmp_result(int c, CondOp op)
{
    switch (op) {
        case COND_GT: return c >  0;
        case COND_LT: return c <  0;
        case COND_GE: return c >= 0;
        case COND_LE: return c <= 0;
        case COND_EQ: return c == 0;
        case COND_NE: return c != 0;
    }
    return 0;
}

int evaluate_condition(Value x, CondOp op, Value y, int line, int col)
{
    int numeric_x = (x.type == VT_INT || x.type == VT_FLOAT);
    int numeric_y = (y.type == VT_INT || y.type == VT_FLOAT);

    /* number <op> number */
    if (numeric_x && numeric_y) {
        double a = (x.type == VT_INT) ? (double)x.i : x.f;
        double b = (y.type == VT_INT) ? (double)y.i : y.f;
        return cmp_result((a > b) - (a < b), op);
    }

    /* bool / string: only == and != */
    if (x.type == y.type && (x.type == VT_BOOL || x.type == VT_STRING) &&
        (op == COND_EQ || op == COND_NE)) {
        if (x.type == VT_BOOL)
            return cmp_result(x.i - y.i, op);
        return cmp_result(strcmp(x.s != NULL ? x.s : "", y.s != NULL ? y.s : ""), op);
    }

    rt_error(line, col, "comparaison invalide entre %s et %s",
             value_type_name(x.type), value_type_name(y.type));
    return 0;
}

int check_condition(int result)
{
    return result == 1;
}
