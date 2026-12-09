#include <stdio.h>
#include "loop.h"
#include "condition.h"
#include "errors.h"
#include "symbol.h"
#include "assignment.h"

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

void exec_for(const ASTNode *node)
{
    Value first = eval_ast(node->left);
    Value last;
    int index = lookupSymbol(node->name);
    int iterations = 0;

    if (rt_failed || index < 0 || first.type != VT_INT)
        return;
    last = eval_ast(node->right);
    if (rt_failed || last.type != VT_INT)
        return;

    for (int i = first.i; i <= last.i && !rt_failed; i++) {
        if (++iterations > MAX_LOOP_ITERATIONS) {
            rt_error(node->line, node->col,
                     "boucle for arretee apres %d iterations", MAX_LOOP_ITERATIONS);
            break;
        }
        assign_variable(node->name, make_int(i), node->line, node->col);
        if (!rt_failed)
            exec_ast(node->other);
        if (i == last.i || i == 2147483647)
            break;
    }
}
