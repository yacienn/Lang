#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "value.h"

/* All checks run ONCE, when the parser reduces the construct, with the
   declarations already in the symbol table. Each reports its errors with
   line and column through sem_error(). */

/* Static type of an expression. Returns 0 if it contains an error
   (already reported). */
int check_expr(const ASTNode *node, ValueType *type);

int check_condition_node(const ASTNode *cond);        /* a <op> b            */
void check_assignment(const ASTNode *node);           /* X := e;             */
void check_array_assignment(const ASTNode *node);     /* X[i] := e;          */
void check_write(const ASTNode *node);                /* write("..%d", X);   */

/* Value of a constant expression (literals and const variables). */
int fold_constant(const ASTNode *node, Value *out);

#endif
