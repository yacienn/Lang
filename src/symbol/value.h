#ifndef VALUE_H
#define VALUE_H

#include <stddef.h>

/* A typed runtime value (int, float, bool, string). */
typedef enum { VT_INT, VT_FLOAT, VT_BOOL, VT_STRING } ValueType;

typedef struct {
    ValueType   type;
    int         i;   /* VT_INT value, or VT_BOOL (0 / 1) */
    double      f;   /* VT_FLOAT value                    */
    const char *s;   /* VT_STRING value (borrowed, not owned) */
} Value;

static inline Value make_int(int i)
{
    Value v = { VT_INT, i, 0.0, NULL };
    return v;
}

static inline Value make_float(double f)
{
    Value v = { VT_FLOAT, 0, f, NULL };
    return v;
}

static inline Value make_bool(int b)
{
    Value v = { VT_BOOL, b ? 1 : 0, 0.0, NULL };
    return v;
}

static inline Value make_string(const char *s)
{
    Value v = { VT_STRING, 0, 0.0, s };
    return v;
}

#endif
