#ifndef LOOP_H
#define LOOP_H

#include "ast.h"

/* Stops endless loops such as  while (x > 0) { }  */
#define MAX_LOOP_ITERATIONS 10000

/* node->left = condition, node->right = body */
void exec_while(const ASTNode *node);

#endif
