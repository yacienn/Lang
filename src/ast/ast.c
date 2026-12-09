#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "ast.h"
#include "symbol.h"
#include "expression.h"
#include "declaration.h"
#include "assignment.h"
#include "loop.h"
#include "errors.h"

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

ASTNode *create_float(double value)
{
    ASTNode *node = new_node(NODE_FLOAT);
    if (node) node->fvalue = value;
    return node;
}

ASTNode *create_bool(int value)
{
    ASTNode *node = new_node(NODE_BOOL);
    if (node) node->value = value ? 1 : 0;
    return node;
}

ASTNode *create_string(const char *text)
{
    ASTNode *node = new_node(NODE_STRING);
    if (node) node->name = copy_str(text);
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

ASTNode *create_matrix_access(const char *name, ASTNode *row, ASTNode *col)
{
    ASTNode *node = new_node(NODE_MATRIX_ACCESS);
    if (node) { node->name = copy_str(name); node->left = row; node->right = col; }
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

ASTNode *create_matrix_assignment(const char *name, ASTNode *row, ASTNode *col, ASTNode *expr)
{
    ASTNode *node = new_node(NODE_MATRIX_ASSIGN);
    if (node) {
        node->name = copy_str(name); node->left = expr;
        node->right = row; node->other = col;
    }
    return node;
}

ASTNode *create_write(const char *format, const char *name)
{
    ASTNode *node = new_node(NODE_WRITE);
    if (node) {
        node->data_type = copy_str(format);   /* format string */
        node->name = name ? copy_str(name) : NULL; /* identifier to display; NULL prints literal */
    }
    return node;
}

ASTNode *create_read(const char *name)
{
    ASTNode *node = new_node(NODE_READ);
    if (node) node->name = copy_str(name);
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

ASTNode *create_for(const char *name, ASTNode *first, ASTNode *last, ASTNode *body)
{
    ASTNode *node = new_node(NODE_FOR);
    if (node) {
        node->name = copy_str(name);
        node->left = first;
        node->right = last;
        node->other = body;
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

ASTNode *set_pos(ASTNode *node, int line, int col)
{
    if (node) {
        node->line = line;
        node->col = col;
    }
    return node;
}

/* ---------------- evaluation ----------------
   Declarations and types were already checked while parsing (semantic.c).
   What remains here can only fail on run-time values (x / y with y == 0,
   a[i] with i out of range): the error is printed once and execution stops. */

Value eval_ast(const ASTNode *node)
{
    Value x, y;

    switch (node->type) {
        case NODE_NUMBER:
            return make_int(node->value);

        case NODE_FLOAT:
            return make_float(node->fvalue);

        case NODE_BOOL:
            return make_bool(node->value);

        case NODE_STRING:
            return make_string(node->name);

        case NODE_VARIABLE:
            return operand_from_idf(node->name, node->line, node->col);

        case NODE_ARRAY_ACCESS:
            x = eval_ast(node->left);
            if (rt_failed)
                return make_int(0);
            return operand_from_array(node->name, x, node->line, node->col);

        case NODE_MATRIX_ACCESS: {
            Value row = eval_ast(node->left), col = eval_ast(node->right);
            if (rt_failed) return make_int(0);
            return operand_from_matrix(node->name, row, col, node->line, node->col);
        }

        case NODE_OPERATION:
            x = eval_ast(node->left);
            y = eval_ast(node->right);
            if (rt_failed)
                return make_int(0);
            return compute_expression(x, (char)node->value, y, node->line, node->col);

        default:
            return make_int(0);
    }
}

/* returns the comparison result; *ok = 0 if evaluation failed */
int eval_condition_ast(const ASTNode *cond, int *ok)
{
    Value x = eval_ast(cond->left);
    Value y = eval_ast(cond->right);
    int result = 0;

    if (!rt_failed)
        result = evaluate_condition(x, (CondOp)cond->value, y, cond->line, cond->col);

    *ok = !rt_failed;
    return *ok ? result : 0;
}

/* ---------------- execution ---------------- */

/* write("text %d text", idf);   %d -> number, %s -> string */
static void exec_write(const ASTNode *node)
{
    const char *fmt = node->data_type;
    const char *p;
    char spec = 0;
    int index;
    int is_string;
    char text[64];

    if (node->name == NULL) {
        fputs(fmt, stdout);
        putchar('\n');
        return;
    }
    index = lookupSymbol(node->name);

    if (index == -1 || symbols[index].size > 0) {
        rt_error(node->line2, node->col2, "variable '%s' invalide dans write", node->name);
        return;
    }

    for (p = fmt; *p; p++) {
        if (p[0] == '%' && (p[1] == 'd' || p[1] == 's' || p[1] == 'f' || p[1] == 'v')) {
            spec = p[1];
            break;
        }
    }

    is_string = (symbols[index].value.type == VT_STRING);
    valueToString(symbols[index].value, text, sizeof text);

    for (p = fmt; *p; p++) {
        if (spec && p[0] == '%' && p[1] == spec) {
            if (is_string)
                fputs(symbols[index].value.s, stdout);
            else
                fputs(text, stdout);
            p++;                              /* skip the d / s */
        } else if (p[0] == '\\' && p[1] == 'n') {
            putchar('\n');
            p++;
        } else {
            putchar(*p);
        }
    }
    putchar('\n');
}

static void exec_read(const ASTNode *node)
{
    int index = lookupSymbol(node->name);
    char input[1024], *end;
    Value v;
    if (index < 0 || symbols[index].constant || symbols[index].size > 0) {
        rt_error(node->line, node->col, "cible invalide pour Read: '%s'", node->name);
        return;
    }
    printf("Read %s: ", node->name);
    fflush(stdout);
    if (scanf("%1023s", input) != 1) {
        rt_error(node->line, node->col, "aucune valeur disponible pour Read('%s')", node->name);
        return;
    }
    if (strcmp(symbols[index].type, "int") == 0) {
        long n = strtol(input, &end, 10);
        if (*input == '\0' || *end != '\0' || n < INT_MIN || n > INT_MAX) { rt_error(node->line, node->col, "entier invalide pour '%s'", node->name); return; }
        v = make_int((int)n);
    } else if (strcmp(symbols[index].type, "float") == 0) {
        double f = strtod(input, &end);
        if (*input == '\0' || *end != '\0') { rt_error(node->line, node->col, "reel invalide pour '%s'", node->name); return; }
        v = make_float(f);
    } else if (strcmp(symbols[index].type, "bool") == 0) {
        if (strcmp(input, "true") == 0 || strcmp(input, "1") == 0) v = make_bool(1);
        else if (strcmp(input, "false") == 0 || strcmp(input, "0") == 0) v = make_bool(0);
        else { rt_error(node->line, node->col, "booleen invalide pour '%s'", node->name); return; }
    } else {
        v = make_string(input);
    }
    assign_variable(node->name, v, node->line, node->col);
}

void exec_ast(const ASTNode *node)
{
    int ok, result;

    for (; node != NULL && !rt_failed; node = node->next) {
        switch (node->type) {

            case NODE_DECLARATION: {
                Value v = eval_ast(node->left);
                declare_variable(node->data_type, node->name, &v, node->line, node->col);
                break;
            }

            case NODE_CONST_DECLARATION: {
                Value v = eval_ast(node->left);
                declare_constant(node->data_type, node->name, &v, node->line, node->col);
                break;
            }

            case NODE_ASSIGNMENT: {
                Value v = eval_ast(node->left);
                if (!rt_failed)
                    assign_variable(node->name, v, node->line, node->col);
                break;
            }

            case NODE_ARRAY_ASSIGN: {
                Value idx = eval_ast(node->other);
                Value val = eval_ast(node->left);
                if (!rt_failed)
                    assign_array_element(node->name, idx, val, node->line, node->col);
                break;
            }

            case NODE_MATRIX_ASSIGN: {
                Value row = eval_ast(node->right), col = eval_ast(node->other);
                Value val = eval_ast(node->left);
                if (!rt_failed) assign_matrix_element(node->name, row, col, val, node->line, node->col);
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

            case NODE_FOR:
                exec_for(node);
                break;

            case NODE_WRITE:
                exec_write(node);
                break;

            case NODE_READ:
                exec_read(node);
                break;

            default:
                break;
        }
    }
}
