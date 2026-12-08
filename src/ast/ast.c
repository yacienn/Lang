
#include "ast.h"
#include <stdio.h>
#include <string.h>

ASTNode *create_number(int value)
{
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL)
        return NULL;

    node->type = NODE_NUMBER;
    node->data.number = value;

    return node;
}

ASTNode *create_variable(const char *name)
{
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL)
        return NULL;

    node->type = NODE_VARIABLE;

    node->data.variable = malloc(strlen(name) + 1);

    if (node->data.variable == NULL) {
        free(node);
        return NULL;
    }

    strcpy(node->data.variable, name);

    return node;
}

ASTNode *create_operation(char operator, ASTNode *left, ASTNode *right)
{
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL)
        return NULL;

    node->type = NODE_OPERATION;

    node->data.operation.operator = operator;
    node->data.operation.left = left;
    node->data.operation.right = right;

    return node;
}

void free_ast(ASTNode *node)
{
    if (node == NULL)
        return;

    switch (node->type) {

        case NODE_NUMBER:
            break;

        case NODE_VARIABLE:
            free(node->data.variable);
            break;

        case NODE_OPERATION:
            free_ast(node->data.operation.left);
            free_ast(node->data.operation.right);
            break;
    }

    free(node);
}
