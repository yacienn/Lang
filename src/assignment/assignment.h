#ifndef ASSIGNMENT_H
#define ASSIGNMENT_H

#include "value.h"

/* Targets and types were checked at parse time. */
void assign_variable(const char *name, Value value, int line, int col);
void assign_array_element(const char *name, Value index, Value value, int line, int col);
void assign_matrix_element(const char *name, Value row, Value column, Value value, int line, int col);

#endif
