#ifndef DECLARATION_H
#define DECLARATION_H

#include "value.h"
#include "ast.h"

/* All take the position of the declared identifier for error messages.
   init == NULL : variable gets the default value of its type */
void declare_variable(const char *type, const char *name, const Value *init, int line, int col);
void declare_constant(const char *type, const char *name, const Value *init, int line, int col);

/* Checks `expr` (types / declared names), evaluates it once, then declares.
   expr is not freed. */
void declare_from_expr(const char *type, const char *name, const ASTNode *expr,
                       int is_const, int line, int col);

/* size_text is the raw text of the size constant, e.g. "30" */
void declare_array(const char *type, const char *name, const char *size_text,
                   int line, int col, int size_line, int size_col);
void declare_matrix(const char *type, const char *name, const char *rows_text,
                    const char *cols_text, int line, int col);

#endif
