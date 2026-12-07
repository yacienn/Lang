#include <stdio.h>
#include "operations.h"

int addOP(int x, int y)
{
    return x + y;
}

int subOP(int x, int y)
{
    return x - y;
}

int mulOP(int x, int y)
{
    return x * y;
}

int divOP(int x, int y)
{
    if (y == 0) {
        printf("Error: Division by zero!\n");
        return 0;
    }

    return x / y;
}