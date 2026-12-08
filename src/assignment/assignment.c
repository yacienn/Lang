#include <stdio.h>
#include "symbol.h"
#include "expression.h"
#include "assignment.h"

void assign_variable(const char *name, int value)
{
    int index = lookupSymbol(name);

    if (index == -1) {
        printf("Semantic Error: Variable '%s' is not declared!\n", name);
    }
    else if (symbols[index].constant) {
        printf("Semantic Error: Cannot modify constant '%s'!\n", name);
    }
    else if (expression_valid) {
        symbols[index].value = value;
        printf("Assignment correct! New value = %d\n", value);
    }

    expression_valid = 1;
}
