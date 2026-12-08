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
    else if (symbols[index].size > 0) {
        printf("Semantic Error: '%s' is an array, use %s[index]!\n", name, name);
    }
    else if (expression_valid) {
        symbols[index].value = value;
        printf("Assignment correct! New value = %d\n", value);
    }

    expression_valid = 1;
}

void assign_array_element(const char *name, int idx, int value)
{
    int index = lookupSymbol(name);

    if (index == -1) {
        printf("Semantic Error: Array '%s' is not declared!\n", name);
    }
    else if (symbols[index].size == 0) {
        printf("Semantic Error: '%s' is not an array!\n", name);
    }
    else if (!expression_valid) {
        /* an error was already reported while evaluating the index / value */
    }
    else if (idx < 0 || idx >= symbols[index].size) {
        printf("Semantic Error: index %d out of bounds for array '%s' (size %d)!\n",
               idx, name, symbols[index].size);
    }
    else {
        symbols[index].cells[idx] = value;
        printf("Assignment correct! %s[%d] = %d\n", name, idx, value);
    }

    expression_valid = 1;
}
