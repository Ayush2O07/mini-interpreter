#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "parser.h"

typedef struct {
    char name[64];
    int value;
} Variable;

extern Variable variables[256];
extern int var_count;

void set_variable(char *name, int value);
int get_variable(char *name);
int evaluate(ASTNode *node);
void execute(ASTNode *node);
void interpret(ASTNode *tree);

#endif
