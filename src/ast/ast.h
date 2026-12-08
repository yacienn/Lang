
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


ASTNode *create_number(int value);
ASTNode *create_variable(const char *name);
ASTNode *create_operation(char operator, ASTNode *left, ASTNode *right);
void free_ast(ASTNode *node);

#endif
