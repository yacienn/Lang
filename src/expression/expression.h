#ifndef EXPRESSION_H
#define EXPRESSION_H

/* Becomes 0 when the expression being parsed has a semantic error. */
extern int expression_valid;

int operand_from_const(const char *text);
int operand_from_idf(const char *name);
int operand_from_array(const char *name, int index);
int compute_expression(int x, const char *op, int y);

#endif
