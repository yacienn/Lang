#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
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

const char *value_type_name(ValueType t)
{
    switch (t) {
        case VT_INT:    return "int";
        case VT_FLOAT:  return "float";
        case VT_BOOL:   return "bool";
        case VT_STRING: return "string";
    }
    return "?";
}

bool type_from_name(const char *type, ValueType *out)
{
    if (strcasecmp(type, "int") == 0)    { *out = VT_INT;    return true; }
    if (strcasecmp(type, "float") == 0)  { *out = VT_FLOAT;  return true; }
    if (strcasecmp(type, "bool") == 0)   { *out = VT_BOOL;   return true; }
    if (strcasecmp(type, "string") == 0) { *out = VT_STRING; return true; }
    return false;
}

bool convertValue(const char *type, Value v, Value *out)
{
    ValueType t;

    if (!type_from_name(type, &t))
        return false;

    if (t == v.type) {
        *out = v;
        return true;
    }

    if (t == VT_FLOAT && v.type == VT_INT) {
        *out = make_float((double)v.i);
        return true;
    }

    return false;
}

void storeScalar(Symbol *sym, Value v)
{
    if (v.type == VT_STRING) {
        /* copy first: v.s may point to the text we are about to free */
        char *copy = strdup(v.s != NULL ? v.s : "");
        free(sym->text);
        sym->text = copy;
        sym->value = make_string(sym->text);
    } else {
        sym->value = v;
    }
}

void valueToString(Value v, char *buf, size_t n)
{
    switch (v.type) {
        case VT_INT:    snprintf(buf, n, "%d", v.i);                       break;
        case VT_FLOAT:  snprintf(buf, n, "%g", v.f);                       break;
        case VT_BOOL:   snprintf(buf, n, "%s", v.i ? "true" : "false");    break;
        case VT_STRING: snprintf(buf, n, "%s", v.s != NULL ? v.s : "");   break;
    }
}

static Value default_value(ValueType t)
{
    switch (t) {
        case VT_INT:   return make_int(0);
        case VT_FLOAT: return make_float(0.0);
        case VT_BOOL:  return make_bool(0);
        default:       return make_string("");
    }
}

bool insertSymbol(const char *type, const char *name, bool constant, const Value *init, int size)
{
    ValueType t;
    Symbol *s;

    /* Silent: callers (declaration.c) report duplicates / full table with
       line and column before calling this. */
    if (name == NULL || type == NULL)
        return false;

    if (strlen(name) >= MAX_NAME_LENGTH || strlen(type) >= MAX_TYPE_LENGTH)
        return false;

    if (!type_from_name(type, &t))
        return false;

    if (lookupSymbol(name) != -1 || symbolCount >= MAX_SYMBOLS)
        return false;

    s = &symbols[symbolCount];
    memset(s, 0, sizeof *s);

    strcpy(s->name, name);
    strcpy(s->type, type);
    s->constant = constant;
    s->size = size;

    if (size > 0) {
        s->cells = calloc((size_t)size, sizeof(Value));
        for (int i = 0; i < size; i++)
            s->cells[i] = default_value(t);
    } else {
        storeScalar(s, init != NULL ? *init : default_value(t));
    }

    symbolCount++;

    return true;
}

void displaySymbolTable(void)
{
    printf("\n========== SYMBOL TABLE ==========\n");

    printf("%-6s %-20s %-10s %-10s %-14s %-6s\n",
           "Index", "Name", "Type", "Constant", "Value", "Size");

    printf("-------------------------------------------------------------------------\n");

    for (int i = 0; i < symbolCount; i++)
    {
        char val[64], size[16];

        if (symbols[i].size > 0) {
            snprintf(val, sizeof val, "-");
            snprintf(size, sizeof size, "%d", symbols[i].size);
        } else {
            char tmp[48];
            valueToString(symbols[i].value, tmp, sizeof tmp);
            if (symbols[i].value.type == VT_STRING)
                snprintf(val, sizeof val, "\"%s\"", tmp);
            else
                snprintf(val, sizeof val, "%s", tmp);
            snprintf(size, sizeof size, "-");
        }

        printf("%-6d %-20s %-10s %-10s %-14s %-6s\n",
               i,
               symbols[i].name,
               symbols[i].type,
               symbols[i].constant ? "YES" : "NO",
               val,
               size);
    }

    printf("=========================================================================\n");
    printf("Total symbols: %d\n\n", symbolCount);
}

void resetSymbolTable(void)
{
    for (int i = 0; i < symbolCount; i++)
    {
        free(symbols[i].text);
        free(symbols[i].cells);
        memset(&symbols[i], 0, sizeof symbols[i]);
    }

    symbolCount = 0;
}
