#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interpreter.h"

Variable variables[256];
int var_count = 0;
void set_variable(char *name, int value) {
    // first check if variable already exists
    int i;
    for(i = 0; i < var_count; i++) {
        if(strcmp(variables[i].name, name) == 0) {
            variables[i].value = value;  // update!
            return;
        }
    }
    // not found ? create new variable
    strcpy(variables[var_count].name, name);
    variables[var_count].value = value;
    var_count++;
}
int get_variable(char *name) {
	int i;
    for(i = 0; i < var_count; i++) {
        if(strcmp(variables[i].name, name) == 0) {
            return variables[i].value;
        }
    }
    printf("Error: variable '%s' not defined!\n", name);
    exit(1);
}
int evaluate(ASTNode *node) {
    if(node == NULL) return 0;

    switch(node->type) {

        case NODE_NUMBER:
            return atoi(node->value);

        case NODE_IDENT:
            return get_variable(node->value);

        case NODE_BINOP:
            if(strcmp(node->op, "+") == 0)
                return evaluate(node->left) + evaluate(node->right);
            if(strcmp(node->op, "-") == 0)
                return evaluate(node->left) - evaluate(node->right);
            if(strcmp(node->op, "*") == 0)
                return evaluate(node->left) * evaluate(node->right);
            if(strcmp(node->op, "/") == 0)
                return evaluate(node->left) / evaluate(node->right);

        case NODE_COMPARE:
            if(strcmp(node->op, "==") == 0)
                return evaluate(node->left) == evaluate(node->right);
            if(strcmp(node->op, "<") == 0)
                return evaluate(node->left) < evaluate(node->right);
            if(strcmp(node->op, ">") == 0)
                return evaluate(node->left) > evaluate(node->right);
    }
    return 0;
}
void execute(ASTNode *node) {
    if(node == NULL) return;

    switch(node->type) {

        case NODE_INT_DECL:
            set_variable(node->value, evaluate(node->right));
            break;

        case NODE_ASSIGN:
            set_variable(node->value, evaluate(node->right));
            break;

        case NODE_PRINT:
            printf("%d\n", evaluate(node->right));
            break;

        case NODE_IF:
            if(evaluate(node->left)) {
                execute(node->body);
            }else{
            	execute(node->right);
			}
            break;

        case NODE_WHILE:
            while(evaluate(node->left)) {
                execute(node->body);
            }
            break;
    }
    execute(node->next);
}
void interpret(ASTNode *tree) {
    execute(tree);
}
