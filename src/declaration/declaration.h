#ifndef DECLARATION_H
#define DECLARATION_H

void declare_variable(const char *type, const char *name, int value);
void declare_constant(const char *type, const char *name, int value);
/* size_text is the raw text of the size constant, e.g. "30" */
void declare_array(const char *type, const char *name, const char *size_text);

#endif
