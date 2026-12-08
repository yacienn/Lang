#include <stdio.h>
#include "symbol.h"
#include "expression.h"
#include "declaration.h"

static void declare(const char *type, const char *name, bool is_const, int value)
{
    if (expression_valid && insertSymbol(type, name, is_const, &value)) {
        printf("%s declaration correct! Value = %d\n",
               is_const ? "Constant" : "Variable", value);
    }
    expression_valid = 1;
}

void declare_variable(const char *type, const char *name, int value)
{
    declare(type, name, false, value);
}

void declare_constant(const char *type, const char *name, int value)
{
    declare(type, name, true, value);
}
