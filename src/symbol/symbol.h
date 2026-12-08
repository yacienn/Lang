
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdbool.h>

#define MAX_SYMBOLS 100
#define MAX_NAME_LENGTH 50
#define MAX_TYPE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char type[MAX_TYPE_LENGTH];
    bool constant;
    int size ; 
    int value ;
} Symbol;

extern Symbol symbols[MAX_SYMBOLS];
extern int symbolCount;

bool insertSymbol(const char *type, const char *name, bool constant , int *value , int size);
int lookupSymbol(const char *name);
void displaySymbolTable(void);

#endif
