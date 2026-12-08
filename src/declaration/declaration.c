#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol.h"
#include "expression.h"
#include "declaration.h"

static void declare(const char *type, const char *name, bool is_const, int value)
{
    if (expression_valid && insertSymbol(type, name, is_const, &value, 0)) {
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

void declare_array(const char *type, const char *name, const char *size_text)
{
    int size;

    if (strcmp(type, "int") != 0 && strcmp(type, "float") != 0) {
        printf("Semantic Error: array '%s' must be of type int or float!\n", name);
        return;
    }

    if (strchr(size_text, '.') != NULL) {
        printf("Semantic Error: size of array '%s' must be an integer constant!\n", name);
        return;
    }

    size = atoi(size_text);
    if (size <= 0) {
        printf("Semantic Error: size of array '%s' must be strictly positive (got %d)!\n",
               name, size);
        return;
    }

    if (insertSymbol(type, name, false, NULL, size))
        printf("Array declaration correct! %s %s[%d]\n", type, name, size);
}
