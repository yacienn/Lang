#ifndef CONDITION_H
#define CONDITION_H

#include "value.h"

typedef enum { COND_GT, COND_LT, COND_GE, COND_LE, COND_EQ, COND_NE } CondOp;

/* Returns 1 if the comparison holds, 0 otherwise. Operand types were checked
   at parse time; a mismatch here is only a defensive run-time error. */
int evaluate_condition(Value x, CondOp op, Value y, int line, int col);
int check_condition(int result);
#endif
