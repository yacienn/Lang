#include "condition.h"
 int execute_block = 1;
int evaluate_condition(int x, CondOp op, int y)
{
    switch (op) {
        case COND_GT: return x >  y;
        case COND_LT: return x <  y;
        case COND_GE: return x >= y;
        case COND_LE: return x <= y;
        case COND_EQ: return x == y;
        case COND_NE: return x != y;
    }
    return 0;
}
int check_condition(int result)
{
    return result == 1;
}