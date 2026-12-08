#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symbol.h"
#include "expression.h"
#include "declaration.h"
#include "assignment.h"
#include "loop.h"

static char *copy_str(const char *s)
{
    char *p = malloc(strlen(s) + 1);
    if (p) strcpy(p, s);
    return p;
}

static ASTNode *new_node(NodeType type)
{
    ASTNode *node = calloc(1, sizeof(ASTNode));
    if (node) node->type = type;
    return node;
}

/* ---------------- constructors ---------------- */

ASTNode *create_number(int value)
{
    ASTNode *node = new_node(NODE_NUMBER);
    if (node) node->value = value;
    return node;
}

ASTNode *create_variable(const char *name)
{
    ASTNode *node = new_node(NODE_VARIABLE);
    if (node) node->name = copy_str(name);
    return node;
}

ASTNode *create_operation(char operator, ASTNode *left, ASTNode *right)
{
    ASTNode *node = new_node(NODE_OPERATION);
    if (node) {
        node->value = operator;
        node->left = left;
        node->right = right;
    }
    return node;
}

ASTNode *create_condition(CondOp op, ASTNode *left, ASTNode *right)
{
    ASTNode *node = new_node(NODE_CONDITION);
    if (node) {
        node->value = op;
        node->left = left;
        node->right = right;
    }
    return node;
}

ASTNode *create_assignment(const char *name, ASTNode *expr)
{
    ASTNode *node = new_node(NODE_ASSIGNMENT);
    if (node) {
        node->name = copy_str(name);
        node->left = expr;
    }
    return node;
}

ASTNode *create_declaration(const char *type, const char *name, ASTNode *expr, int is_const)
{
    ASTNode *node = new_node(is_const ? NODE_CONST_DECLARATION : NODE_DECLARATION);
    if (node) {
        node->data_type = copy_str(type);
        node->name = copy_str(name);
        node->left = expr;
    }
    return node;
}

ASTNode *create_array_access(const char *name, ASTNode *index)
{
    ASTNode *node = new_node(NODE_ARRAY_ACCESS);
    if (node) {
        node->name = copy_str(name);
        node->left = index;
    }
    return node;
}

ASTNode *create_array_assignment(const char *name, ASTNode *index, ASTNode *expr)
{
    ASTNode *node = new_node(NODE_ARRAY_ASSIGN);
    if (node) {
        node->name = copy_str(name);
        node->other = index;
        node->left = expr;
    }
    return node;
}

ASTNode *create_if(ASTNode *cond, ASTNode *then_body, ASTNode *else_body)
{
    ASTNode *node = new_node(NODE_IF);
    if (node) {
        node->left = cond;
        node->right = then_body;
        node->other = else_body;
    }
    return node;
}

ASTNode *create_while(ASTNode *cond, ASTNode *body)
{
    ASTNode *node = new_node(NODE_WHILE);
    if (node) {
        node->left = cond;
        node->right = body;
    }
    return node;
}

ASTNode *append_statement(ASTNode *list, ASTNode *stmt)
{
    ASTNode *p;
    if (list == NULL)
        return stmt;
    for (p = list; p->next != NULL; p = p->next)
        ;
    p->next = stmt;
    return list;
}

void free_ast(ASTNode *node)
{
    while (node != NULL) {
        ASTNode *next = node->next;

        free_ast(node->left);
        free_ast(node->right);
        free_ast(node->other);
        free(node->name);
        free(node->data_type);
        free(node);

        node = next;
    }
}

/* ---------------- evaluation ---------------- */

int eval_ast(const ASTNode *node)
{
    char op[2] = {0, 0};
    int x, y;

    switch (node->type) {
        case NODE_NUMBER:
            return node->value;

        case NODE_VARIABLE:
            return operand_from_idf(node->name);

        case NODE_ARRAY_ACCESS:
            x = eval_ast(node->left);
            return operand_from_array(node->name, x);

        case NODE_OPERATION:
            x = eval_ast(node->left);
            y = eval_ast(node->right);
            op[0] = (char)node->value;
            return compute_expression(x, op, y);

        default:
            return 0;
    }
}

/* returns the comparison result; *ok = 0 if an operand had a semantic error */
int eval_condition_ast(const ASTNode *cond, int *ok)
{
    int x = eval_ast(cond->left);
    int y = eval_ast(cond->right);

    if (!expression_valid) {
        expression_valid = 1;
        *ok = 0;
        return 0;
    }

    *ok = 1;
    return evaluate_condition(x, (CondOp)cond->value, y);
}

/* ---------------- execution ---------------- */

void exec_ast(const ASTNode *node)
{
    int ok, result;

    for (; node != NULL; node = node->next) {
        switch (node->type) {

            case NODE_DECLARATION:
                declare_variable(node->data_type, node->name, eval_ast(node->left));
                break;

            case NODE_CONST_DECLARATION:
                declare_constant(node->data_type, node->name, eval_ast(node->left));
                break;

            case NODE_ASSIGNMENT:
                assign_variable(node->name, eval_ast(node->left));
                break;

            case NODE_ARRAY_ASSIGN: {
                int idx = eval_ast(node->other);
                int val = eval_ast(node->left);
                assign_array_element(node->name, idx, val);
                break;
            }

            case NODE_IF:
                result = eval_condition_ast(node->left, &ok);
                if (ok) {
                    if (check_condition(result))
                        exec_ast(node->right);
                    else
                        exec_ast(node->other);
                }
                break;

            case NODE_WHILE:
                exec_while(node);
                break;

            default:
                break;
        }
    }
}
