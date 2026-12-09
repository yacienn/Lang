#ifndef AST_H
#define AST_H

#include <stdlib.h>
#include "condition.h"
#include "value.h"

typedef enum {
    NODE_NUMBER,
    NODE_FLOAT,
    NODE_BOOL,
    NODE_STRING,
    NODE_VARIABLE,
    NODE_OPERATION,
    NODE_ASSIGNMENT,
    NODE_WHILE,
    NODE_FOR,
    NODE_CONDITION,
    NODE_DECLARATION,
    NODE_CONST_DECLARATION,
    NODE_IF,
    NODE_ARRAY_ACCESS,
    NODE_MATRIX_ACCESS,
    NODE_ARRAY_ASSIGN,
    NODE_MATRIX_ASSIGN,
    NODE_WRITE,
    NODE_READ
} NodeType;

typedef struct ASTNode {
    NodeType type;

    int   value;                /* int value | bool 0/1 | operator char | CondOp */
    double fvalue;              /* float value */
    char *name;                 /* variable / assignment target / declared name */
    char *data_type;            /* "int", "float", ... (declarations) */

    struct ASTNode *left;       /* operand 1 | assigned expr | condition */
    struct ASTNode *right;      /* operand 2 | body of while / if        */
    struct ASTNode *other;      /* else body of if                       */
    struct ASTNode *next;       /* next statement in the same block      */

    int line, col;              /* source position (operator / identifier / keyword) */
    int line2, col2;            /* write: position of the identifier                 */
} ASTNode;

/* expressions */
ASTNode *create_number(int value);
ASTNode *create_float(double value);
ASTNode *create_bool(int value);
ASTNode *create_string(const char *text);   /* text in ->name */
ASTNode *create_variable(const char *name);
ASTNode *create_operation(char operator, ASTNode *left, ASTNode *right);
ASTNode *create_array_access(const char *name, ASTNode *index);   /* left = index */
ASTNode *create_matrix_access(const char *name, ASTNode *row, ASTNode *col);
ASTNode *create_condition(CondOp op, ASTNode *left, ASTNode *right);

/* statements */
ASTNode *create_assignment(const char *name, ASTNode *expr);
ASTNode *create_declaration(const char *type, const char *name, ASTNode *expr, int is_const);
ASTNode *create_array_assignment(const char *name, ASTNode *index, ASTNode *expr); /* other = index, left = expr */
ASTNode *create_matrix_assignment(const char *name, ASTNode *row, ASTNode *col, ASTNode *expr);
ASTNode *create_write(const char *format, const char *name);        /* data_type = format, name = idf */
ASTNode *create_read(const char *name);
ASTNode *create_if(ASTNode *cond, ASTNode *then_body, ASTNode *else_body);
ASTNode *create_while(ASTNode *cond, ASTNode *body);
ASTNode *create_for(const char *name, ASTNode *first, ASTNode *last, ASTNode *body);
ASTNode *append_statement(ASTNode *list, ASTNode *stmt);   /* list may be NULL */

/* records where the construct starts; returns node */
ASTNode *set_pos(ASTNode *node, int line, int col);

void free_ast(ASTNode *node);

/* evaluation / execution */
Value eval_ast(const ASTNode *node);                /* value of an expression */
int  eval_condition_ast(const ASTNode *cond, int *ok);
void exec_for(const ASTNode *node);
void exec_ast(const ASTNode *node);                 /* runs node and its ->next chain */

#endif
