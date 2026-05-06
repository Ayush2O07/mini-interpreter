#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

typedef enum {
    NODE_INT_DECL,
    NODE_ASSIGN,
    NODE_PRINT,
    NODE_IF,
    NODE_WHILE,
    NODE_BINOP,
    NODE_NUMBER,
    NODE_IDENT,
    NODE_COMPARE,
} NodeType;

typedef struct ASTNode {
    NodeType type;
    char value[64];
    char op[4];
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *body;
    struct ASTNode *next;
} ASTNode;

ASTNode *parse();
void print_ast(ASTNode *node, int indent);
void free_ast(ASTNode *node);

#endif
