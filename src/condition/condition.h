#ifndef CONDITION_H
#define CONDITION_H

typedef enum { COND_GT, COND_LT, COND_GE, COND_LE, COND_EQ, COND_NE } CondOp;

/* Returns 1 if the comparison holds, 0 otherwise. */
int evaluate_condition(int x, CondOp op, int y);

#endif
