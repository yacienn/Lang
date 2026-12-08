
#ifndef AST_H
#define AST_H

#include <stdlib.h>

typedef enum {
    NODE_NUMBER,
    NODE_VARIABLE,
    NODE_OPERATION,
    NODE_ASSIGNMENT,
    NODE_WHILE
} NodeType;

typedef struct ASTNode {
    NodeType type;

    struct ASTNode *left;
    struct ASTNode *right;

} ASTNode;

#endif
