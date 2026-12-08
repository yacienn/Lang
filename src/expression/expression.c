#include <stdio.h>
#include <stdlib.h>
#include "symbol.h"
#include "operations.h"
#include "expression.h"

int expression_valid = 1;

int operand_from_const(const char *text)
{
    return atoi(text);
}

int operand_from_idf(const char *name)
{
    int index = lookupSymbol(name);

    if (index == -1) {
        printf("Semantic Error: Variable '%s' is not declared!\n", name);
        expression_valid = 0;
        return 0;
    }
    if (symbols[index].size > 0) {
        printf("Semantic Error: '%s' is an array, use %s[index]!\n", name, name);
        expression_valid = 0;
        return 0;
    }
    return symbols[index].value;
}

int operand_from_array(const char *name, int idx)
{
    int index = lookupSymbol(name);

    if (index == -1) {
        printf("Semantic Error: Array '%s' is not declared!\n", name);
        expression_valid = 0;
        return 0;
    }
    if (symbols[index].size == 0) {
        printf("Semantic Error: '%s' is not an array!\n", name);
        expression_valid = 0;
        return 0;
    }
    if (idx < 0 || idx >= symbols[index].size) {
        printf("Semantic Error: index %d out of bounds for array '%s' (size %d)!\n",
               idx, name, symbols[index].size);
        expression_valid = 0;
        return 0;
    }
    return symbols[index].cells[idx];
}

int compute_expression(int x, const char *op, int y)
{
    switch (op[0]) {
        case '+': return addOP(x, y);
        case '-': return subOP(x, y);
        case '*': return mulOP(x, y);
        case '/':
            if (y == 0) {
                printf("Semantic Error: Division by zero!\n");
                expression_valid = 0;
                return 0;
            }
            return divOP(x, y);
        default:
            printf("Semantic Error: Unknown operator!\n");
            expression_valid = 0;
            return 0;
    }
}
