#include <stdio.h>
#include <string.h>
#include "semantic.h"
#include "symbol.h"
#include "errors.h"

static int is_numeric(ValueType t)
{
    return t == VT_INT || t == VT_FLOAT;
}

static int assignable(ValueType target, ValueType value)
{
    return target == value || (target == VT_FLOAT && value == VT_INT);
}

static int is_zero(Value v)
{
    return (v.type == VT_INT && v.i == 0) || (v.type == VT_FLOAT && v.f == 0.0);
}

/* ---------- constant folding (no output, no error) ---------- */

int fold_constant(const ASTNode *n, Value *out)
{
    Value a, b;

    switch (n->type) {
        case NODE_NUMBER: *out = make_int(n->value);   return 1;
        case NODE_FLOAT:  *out = make_float(n->fvalue); return 1;

        case NODE_VARIABLE: {
            int i = lookupSymbol(n->name);

            if (i < 0 || !symbols[i].constant || symbols[i].size > 0)
                return 0;
            if (symbols[i].value.type != VT_INT && symbols[i].value.type != VT_FLOAT)
                return 0;
            *out = symbols[i].value;
            return 1;
        }

        case NODE_OPERATION: {
            char op = (char)n->value;

            if (!fold_constant(n->left, &a) || !fold_constant(n->right, &b))
                return 0;
            if (op == '/' && is_zero(b))
                return 0;

            if (a.type == VT_INT && b.type == VT_INT) {
                switch (op) {
                    case '+': *out = make_int(a.i + b.i); return 1;
                    case '-': *out = make_int(a.i - b.i); return 1;
                    case '*': *out = make_int(a.i * b.i); return 1;
                    case '/': *out = make_int(a.i / b.i); return 1;
                }
            } else {
                double x = (a.type == VT_INT) ? (double)a.i : a.f;
                double y = (b.type == VT_INT) ? (double)b.i : b.f;

                switch (op) {
                    case '+': *out = make_float(x + y); return 1;
                    case '-': *out = make_float(x - y); return 1;
                    case '*': *out = make_float(x * y); return 1;
                    case '/': *out = make_float(x / y); return 1;
                }
            }
            return 0;
        }

        default:
            return 0;
    }
}

/* ---------- X[index] (read or write) ---------- */

static int check_array_ref(const char *name, const ASTNode *idx,
                           int line, int col, ValueType *type)
{
    int i = lookupSymbol(name);
    int ok = 1;
    ValueType it;
    Value k;

    if (i < 0) {
        sem_error(line, col, "tableau '%s' non declare", name);
        ok = 0;
    } else if (symbols[i].size == 0 || symbols[i].rows > 0) {
        sem_error(line, col, "'%s' n'est pas un tableau", name);
        ok = 0;
    }

    if (!check_expr(idx, &it)) {
        ok = 0;
    } else if (it != VT_INT) {
        sem_error(idx->line, idx->col,
                  "l'index du tableau '%s' doit etre un entier (type %s)",
                  name, value_type_name(it));
        ok = 0;
    } else if (ok && fold_constant(idx, &k) && (k.i < 0 || k.i >= symbols[i].size)) {
        sem_error(idx->line, idx->col,
                  "index %d hors limites pour le tableau '%s' (taille %d)",
                  k.i, name, symbols[i].size);
        ok = 0;
    }

    if (ok)
        type_from_name(symbols[i].type, type);
    return ok;
}

int check_matrix(const ASTNode *n, ValueType *element_type)
{
    int i = lookupSymbol(n->name);
    ValueType rt, ct;
    if (i < 0 || symbols[i].rows <= 0) {
        sem_error(n->line, n->col, "'%s' n'est pas une matrice declaree", n->name);
        return 0;
    }
    if (!check_expr(n->left, &rt) || !check_expr(n->right, &ct)) return 0;
    if (rt != VT_INT || ct != VT_INT) {
        sem_error(n->line, n->col, "les indices de matrice doivent etre des entiers");
        return 0;
    }
    type_from_name(symbols[i].type, element_type);
    return 1;
}

/* ---------- expressions ---------- */

int check_expr(const ASTNode *n, ValueType *t)
{
    ValueType lt, rt;
    Value k;
    int okl, okr;

    switch (n->type) {
        case NODE_NUMBER: *t = VT_INT;    return 1;
        case NODE_FLOAT:  *t = VT_FLOAT;  return 1;
        case NODE_BOOL:   *t = VT_BOOL;   return 1;
        case NODE_STRING: *t = VT_STRING; return 1;

        case NODE_VARIABLE: {
            int i = lookupSymbol(n->name);

            if (i < 0) {
                sem_error(n->line, n->col, "variable '%s' non declaree", n->name);
                return 0;
            }
            if (symbols[i].size > 0) {
                sem_error(n->line, n->col, "'%s' est un tableau, utiliser %s[index]",
                          n->name, n->name);
                return 0;
            }
            type_from_name(symbols[i].type, t);
            return 1;
        }

        case NODE_ARRAY_ACCESS:
            return check_array_ref(n->name, n->left, n->line, n->col, t);

        case NODE_MATRIX_ACCESS:
            return check_matrix(n, t);

        case NODE_OPERATION:
            okl = check_expr(n->left, &lt);
            okr = check_expr(n->right, &rt);
            if (!okl || !okr)
                return 0;

            if (!is_numeric(lt) || !is_numeric(rt)) {
                sem_error(n->line, n->col,
                          "incompatibilite de types: l'operateur '%c' exige des "
                          "operandes numeriques (%s et %s)",
                          (char)n->value, value_type_name(lt), value_type_name(rt));
                return 0;
            }
            if (n->value == '/' && fold_constant(n->right, &k) && is_zero(k)) {
                sem_error(n->line, n->col, "division par zero");
                return 0;
            }
            *t = (lt == VT_INT && rt == VT_INT) ? VT_INT : VT_FLOAT;
            return 1;

        default:
            return 0;
    }
}

/* ---------- conditions ---------- */

int check_condition_node(const ASTNode *c)
{
    ValueType a, b;
    int okl = check_expr(c->left, &a);
    int okr = check_expr(c->right, &b);

    if (!okl || !okr)
        return 0;

    if (is_numeric(a) && is_numeric(b))
        return 1;

    if (a == b) {                       /* bool / string: only == and != */
        if (c->value != COND_EQ && c->value != COND_NE) {
            sem_error(c->line, c->col,
                      "incompatibilite de types: seuls == et != comparent deux valeurs %s",
                      value_type_name(a));
            return 0;
        }
        return 1;
    }

    sem_error(c->line, c->col, "incompatibilite de types: impossible de comparer %s avec %s",
              value_type_name(a), value_type_name(b));
    return 0;
}

/* ---------- statements ---------- */

void check_assignment(const ASTNode *n)
{
    ValueType vt, tt;
    int okv = check_expr(n->left, &vt);
    int i = lookupSymbol(n->name);

    if (i < 0) {
        sem_error(n->line, n->col, "variable '%s' non declaree", n->name);
        return;
    }
    if (symbols[i].constant) {
        sem_error(n->line, n->col, "modification de la constante '%s' interdite", n->name);
        return;
    }
    if (symbols[i].size > 0) {
        sem_error(n->line, n->col, "'%s' est un tableau, utiliser %s[index]",
                  n->name, n->name);
        return;
    }
    if (!okv)
        return;

    type_from_name(symbols[i].type, &tt);
    if (!assignable(tt, vt))
        sem_error(n->line, n->col,
                  "incompatibilite de types: impossible d'affecter une valeur %s "
                  "a la variable %s '%s'",
                  value_type_name(vt), symbols[i].type, n->name);
}

void check_array_assignment(const ASTNode *n)
{
    ValueType et, vt;
    int oka = check_array_ref(n->name, n->other, n->line, n->col, &et);
    int okv = check_expr(n->left, &vt);

    if (oka && okv && !assignable(et, vt))
        sem_error(n->line, n->col,
                  "incompatibilite de types: impossible d'affecter une valeur %s "
                  "a un element du tableau %s '%s'",
                  value_type_name(vt), value_type_name(et), n->name);
}

void check_matrix_assignment(const ASTNode *n)
{
    ValueType et, vt;
    ASTNode probe = *n;
    probe.left = n->right;
    probe.right = n->other;
    if (!check_matrix(&probe, &et)) return;
    if (check_expr(n->left, &vt) && !assignable(et, vt))
        sem_error(n->line, n->col, "type incompatible pour l'affectation a la matrice '%s'", n->name);
}

void check_write(const ASTNode *n)
{
    const char *p;
    char spec = 0;
    int i;

    if (n->name == NULL) return; /* Write("literal"); */
    i = lookupSymbol(n->name);

    if (i < 0) {
        sem_error(n->line2, n->col2, "variable '%s' non declaree", n->name);
        return;
    }
    if (symbols[i].size > 0) {
        sem_error(n->line2, n->col2, "'%s' est un tableau, utiliser %s[index]",
                  n->name, n->name);
        return;
    }

    for (p = n->data_type; *p; p++) {
        if (p[0] == '%' && (p[1] == 'd' || p[1] == 's' || p[1] == 'f' || p[1] == 'v')) {
            spec = p[1];
            break;
        }
    }
    if (spec == 0) {
        sem_error(n->line, n->col, "write exige un format %%d, %%f, %%s ou %%v");
        return;
    }

    {
        int is_string = (strcmp(symbols[i].type, "string") == 0);

        if (spec == 'd' && is_string)
            sem_error(n->line, n->col,
                      "incompatibilite de types: le format %%d ne convient pas a la chaine '%s'",
                      n->name);
        else if (spec == 's' && !is_string)
            sem_error(n->line, n->col,
                      "incompatibilite de types: le format %%s ne convient pas a '%s' (%s)",
                      n->name, symbols[i].type);
        else if (spec == 'f' && strcmp(symbols[i].type, "int") != 0 &&
                 strcmp(symbols[i].type, "float") != 0)
            sem_error(n->line, n->col, "le format %%f exige une valeur numerique");
    }
}

void check_read(const ASTNode *n)
{
    int i = lookupSymbol(n->name);
    if (i < 0) {
        sem_error(n->line, n->col, "variable '%s' non declaree dans Read", n->name);
        return;
    }
    if (symbols[i].constant || symbols[i].size > 0)
        sem_error(n->line, n->col, "Read exige une variable modifiable scalaire: '%s'", n->name);
}

void check_for(const ASTNode *n)
{
    int i = lookupSymbol(n->name);
    ValueType a, b, target;
    int oka = check_expr(n->left, &a);
    int okb = check_expr(n->right, &b);

    if (i < 0) {
        sem_error(n->line, n->col, "variable de boucle '%s' non declaree", n->name);
        return;
    }
    if (symbols[i].constant || symbols[i].size > 0) {
        sem_error(n->line, n->col, "variable de boucle '%s' doit etre modifiable", n->name);
        return;
    }
    type_from_name(symbols[i].type, &target);
    if (target != VT_INT)
        sem_error(n->line, n->col, "variable de boucle '%s' doit etre de type int", n->name);
    if (oka && a != VT_INT)
        sem_error(n->left->line, n->left->col, "borne de boucle doit etre de type int");
    if (okb && b != VT_INT)
        sem_error(n->right->line, n->right->col, "borne de boucle doit etre de type int");
}
