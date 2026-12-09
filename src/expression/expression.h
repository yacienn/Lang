#ifndef EXPRESSION_H
#define EXPRESSION_H

#include "value.h"

/* "12" / "3.5" -> int or float value, optionally negated */
Value operand_from_const(const char *text, int negative);

/* Evaluation helpers. Types and declarations were checked at parse time;
   line/col are only used for the rare run-time errors. */
Value operand_from_idf(const char *name, int line, int col);
Value operand_from_array(const char *name, Value index, int line, int col);
Value operand_from_matrix(const char *name, Value row, Value column, int line, int col);
Value compute_expression(Value x, char op, Value y, int line, int col);

#endif
