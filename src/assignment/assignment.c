#include <stdio.h>
#include "symbol.h"
#include "errors.h"
#include "assignment.h"

void assign_variable(const char *name, Value value, int line, int col)
{
    int index = lookupSymbol(name);
    Value v;
    char text[64];

    if (index == -1 || symbols[index].constant || symbols[index].size > 0 ||
        !convertValue(symbols[index].type, value, &v)) {      /* defensive */
        rt_error(line, col, "affectation invalide a '%s'", name);
        return;
    }

    storeScalar(&symbols[index], v);
    valueToString(symbols[index].value, text, sizeof text);
    printf("Assignment correct! New value = %s\n", text);
}

void assign_array_element(const char *name, Value idxv, Value value, int line, int col)
{
    int index = lookupSymbol(name);
    Value v;
    char text[64];

    if (index == -1 || symbols[index].size == 0 || idxv.type != VT_INT ||
        !convertValue(symbols[index].type, value, &v)) {      /* defensive */
        rt_error(line, col, "affectation invalide au tableau '%s'", name);
        return;
    }
    if (idxv.i < 0 || idxv.i >= symbols[index].size) {
        rt_error(line, col, "index %d hors limites pour le tableau '%s' (taille %d)",
                 idxv.i, name, symbols[index].size);
        return;
    }

    symbols[index].cells[idxv.i] = v;
    valueToString(v, text, sizeof text);
    printf("Assignment correct! %s[%d] = %s\n", name, idxv.i, text);
}
