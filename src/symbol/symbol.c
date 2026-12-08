
#include <stdio.h>
#include <string.h>
#include "symbol.h"

Symbol symbols[MAX_SYMBOLS];
int symbolCount = 0;

int lookupSymbol(const char *name)
{
    for (int i = 0; i < symbolCount; i++)
    {
        if (strcmp(symbols[i].name, name) == 0)
            return i;
    }

    return -1;
}

bool insertSymbol(const char *type, const char *name, bool constant, int *value , int size)
{
    if (name == NULL || type == NULL)
    {
        printf("Error: Invalid symbol name or type\n");
        return false;
    }

    if (strlen(name) >= MAX_NAME_LENGTH ||
        strlen(type) >= MAX_TYPE_LENGTH)
    {
        printf("Error: Name or type too long\n");
        return false;
    }

    if (lookupSymbol(name) != -1)
    {
        printf("Semantic Error: Variable '%s' already declared\n", name);
        return false;
    }

    if (symbolCount >= MAX_SYMBOLS)
    {
        printf("Error: Symbol table is full\n");
        return false;
    }

    strcpy(symbols[symbolCount].name, name);
    strcpy(symbols[symbolCount].type, type);

    symbols[symbolCount].constant = constant;

    symbols[symbolCount].value = (value != NULL) ? *value : 0;

    symbolCount++;

    return true;
}

void displaySymbolTable(void)
{
    printf("\n========== SYMBOL TABLE ==========\n");

    printf("%-10s %-20s %-15s %-10s %-10s %-10s \n",
           "Index", "Name", "Type", "Constant", "Value" , "Size");

    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < symbolCount; i++)
    {
        printf("%-10d %-20s %-15s %-10s %-10d\n",
               i,
               symbols[i].name,
               symbols[i].type,
               symbols[i].constant ? "YES" : "NO",
               symbols[i].value , 
               symbols[i].size
            );
    }

    printf("===============================================================\n");
    printf("Total symbols: %d\n\n", symbolCount);
}
