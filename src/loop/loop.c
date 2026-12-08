#include <stdio.h>
#include "loop.h"
#include "condition.h"

void exec_while(const ASTNode *node)
{
    int iterations = 0;

    for (;;) {
        int ok;
        int result = eval_condition_ast(node->left, &ok);

        if (!ok)                          /* semantic error in condition */
            break;
        if (!check_condition(result))     /* condition false: leave loop */
            break;

        if (++iterations > MAX_LOOP_ITERATIONS) {
            printf("Runtime Error: while loop stopped after %d iterations "
                   "(possible infinite loop)\n", MAX_LOOP_ITERATIONS);
            break;
        }

        exec_ast(node->right);            /* run the body again */
    }
}
