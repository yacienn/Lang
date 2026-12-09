
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdbool.h>
#include <stddef.h>
#include "value.h"

#define MAX_SYMBOLS 100
#define MAX_NAME_LENGTH 50
#define MAX_TYPE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char type[MAX_TYPE_LENGTH];
    bool constant;
    int size;       /* 0 = scalar, N > 0 = array of N elements */
    int rows;       /* matrix rows; 0 for scalar and vector */
    int cols;       /* matrix columns; 0 for scalar and vector */
    Value value;    /* scalar value (for a string, value.s == text) */
    char *text;     /* owned copy of a string variable's text   */
    Value *cells;   /* array storage (NULL for scalars)         */
} Symbol;

extern Symbol symbols[MAX_SYMBOLS];
extern int symbolCount;

/* init may be NULL (default value of the type is used) */
bool insertSymbol(const char *type, const char *name, bool constant, const Value *init, int size);
int lookupSymbol(const char *name);
void displaySymbolTable(void);
void resetSymbolTable(void);   /* empties the table (used between two compilations) */

/* ---- typed values ---- */
const char *value_type_name(ValueType t);
bool type_from_name(const char *type, ValueType *out);

/* Converts v so it can be stored in a variable of type `type`
   (int -> float is allowed). Returns false if incompatible. */
bool convertValue(const char *type, Value v, Value *out);

/* Stores an already converted value in a scalar symbol. */
void storeScalar(Symbol *sym, Value v);

/* Text of a value: 5, 3.5, true, abc */
void valueToString(Value v, char *buf, size_t n);

#endif
