#include <stdio.h>
#include "loop.h"
#include "condition.h"
#include "errors.h"

void exec_while(const ASTNode *node)
{
    int iterations = 0;

    for (;;) {
        int ok;
        int result = eval_condition_ast(node->left, &ok);

        if (!ok)                          /* run-time error already reported */
            break;
        if (!check_condition(result))     /* condition false: leave loop */
            break;

        if (++iterations > MAX_LOOP_ITERATIONS) {
            rt_error(node->line, node->col,
                     "boucle while arretee apres %d iterations (boucle infinie possible)",
                     MAX_LOOP_ITERATIONS);
            break;
        }

        exec_ast(node->right);            /* run the body again */
        if (rt_failed)
            break;
    }
}
