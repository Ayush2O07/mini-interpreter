#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "parser.h"
static int cur = 0;
static ASTNode *parse_statement();
static ASTNode *parse_expression();
static ASTNode *parse_comparison();
static ASTNode *parse_block();
static ASTNode *parse_primary();
static ASTNode *parse_term();
static Token *peek() {
    return &tokens[cur];
}
static Token *consume() {
    return &tokens[cur++];
}
static Token *expect(TokenType type) {
    if(peek()->type != type) {
        printf("Parse error: unexpected token '%s'\n", peek()->value);
        exit(1);
    }
    return consume();
}
static ASTNode *new_node(NodeType type) {
    ASTNode *node = malloc(sizeof(ASTNode));
    node->type  = type;
    node->value[0] = '\0';
    node->op[0]    = '\0';
    node->left  = NULL;
    node->right = NULL;
    node->body  = NULL;
    node->next  = NULL;
    return node;
}
static ASTNode *parse_primary() {
    Token *t = peek();

    if(t->type == TOK_NUMBER) {
        ASTNode *node = new_node(NODE_NUMBER);
        strcpy(node->value, consume()->value);
        return node;
    }
    else if(t->type == TOK_IDENT) {
        ASTNode *node = new_node(NODE_IDENT);
        strcpy(node->value, consume()->value);
        return node;
    }
    else if(t->type == TOK_LPAREN) {
        consume();
        ASTNode *node = parse_expression();
        expect(TOK_RPAREN);
        return node;
    }

    printf("Parse error: expected number or identifier got '%s'\n", t->value);
    exit(1);
}
static ASTNode *parse_term() {
    ASTNode *left = parse_primary();

    while(peek()->type == TOK_MULTIPLY || 
          peek()->type == TOK_DIVIDE) {
        Token *op = consume();
        ASTNode *right = parse_primary();
        ASTNode *node = new_node(NODE_BINOP);
        strcpy(node->op, op->value);
        node->left = left;
        node->right = right;
        left = node;
    }
    return left;
}
static ASTNode *parse_expression() {
    ASTNode *left = parse_term();

    while(peek()->type == TOK_PLUS || 
          peek()->type == TOK_MINUS) {
        Token *op = consume();
        ASTNode *right = parse_term();
        ASTNode *node = new_node(NODE_BINOP);
        strcpy(node->op, op->value);
        node->left = left;
        node->right = right;
        left = node;
    }
    return left;
}
static ASTNode *parse_comparison() {
    ASTNode *left = parse_expression();

    if(peek()->type == TOK_EQEQ ||
       peek()->type == TOK_LT   ||
       peek()->type == TOK_GT) {
        Token *op = consume();
        ASTNode *right = parse_expression();
        ASTNode *node = new_node(NODE_COMPARE);
        strcpy(node->op, op->value);
        node->left = left;
        node->right = right;
        return node;
    }
    return left;
}
static ASTNode *parse_statement() {
    Token *t = peek();

    if(t->type == TOK_INT) {
        consume();                    // eat int
        ASTNode *node = new_node(NODE_INT_DECL);
        Token *name = expect(TOK_IDENT); // must have name
        strcpy(node->value, name->value);
        expect(TOK_EQ);               // must have =
        node->right = parse_expression(); // the value
        expect(TOK_SEMICOLON);        // must have ;
        return node;
    }
    else if(t->type == TOK_PRINT) {
    consume();
    ASTNode *node = new_node(NODE_PRINT);
    node->right = parse_expression();
    expect(TOK_SEMICOLON);
    return node;
}
 else if(t->type == TOK_IF) {
        consume();              // eat if
        ASTNode *node = new_node(NODE_IF);
        expect(TOK_LPAREN);     // eat (
        node->left = parse_comparison(); // condition
        expect(TOK_RPAREN);     // eat )
        node->body = parse_block();     // { }
           if(peek()->type == TOK_ELSE) {
        consume();
        node->right = parse_block();
    }
    return node;
}
    else if(t->type == TOK_WHILE) {
        consume();              // eat WHILE
        ASTNode *node = new_node(NODE_WHILE);
        expect(TOK_LPAREN);     // eat (
        node->left = parse_comparison(); // condition
        expect(TOK_RPAREN);     // eat )
        node->body = parse_block();     // { }
        return node;
    }
    else if(t->type == TOK_IDENT) {
        ASTNode *node = new_node(NODE_ASSIGN);
        Token *name = consume();
        strcpy(node->value, name->value);
        expect(TOK_EQ);
        node->right = parse_expression();
        expect(TOK_SEMICOLON);
        return node;
    }
    else {
        printf("Parse error: unexpected token '%s'\n", t->value);
        exit(1);
    }
}
static ASTNode *parse_block() {
    expect(TOK_LBRACES);      // eat {
    ASTNode *head = NULL;
    ASTNode *tail = NULL;

    while(peek()->type != TOK_RBRACES && 
          peek()->type != TOK_EOF) {
        ASTNode *stmt = parse_statement();
        if(head == NULL) {
            head = stmt;
            tail = stmt;
        } else {
            tail->next = stmt;
            tail = stmt;
        }
    }
    expect(TOK_RBRACES);      // eat }
    return head;
}
ASTNode *parse() {
    cur = 0;
    ASTNode *head = NULL;
    ASTNode *tail = NULL;

    while(peek()->type != TOK_EOF) {
        ASTNode *stmt = parse_statement();
        if(head == NULL) {
            head = stmt;
            tail = stmt;
        } else {
            tail->next = stmt;
            tail = stmt;
        }
    }
    return head;
}
void free_ast(ASTNode *node) {
    if(node == NULL) return;
    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->body);
    free_ast(node->next);
    free(node);
}
void print_ast(ASTNode *node, int indent) {
    if(node == NULL) return;
int i;
    for(i = 0; i < indent; i++) printf("  ");

    switch(node->type) {
        case NODE_INT_DECL:
            printf("INT_DECL: %s\n", node->value);
            print_ast(node->right, indent + 1);
            break;
        case NODE_ASSIGN:
            printf("ASSIGN: %s\n", node->value);
            print_ast(node->right, indent + 1);
            break;
        case NODE_PRINT:
            printf("PRINT:\n");
            print_ast(node->right, indent + 1);
            break;
        case NODE_IF:
            printf("IF:\n");
            print_ast(node->left, indent + 1);
            print_ast(node->body, indent + 1);
            break;
        case NODE_WHILE:
            printf("WHILE:\n");
            print_ast(node->left, indent + 1);
            print_ast(node->body, indent + 1);
            break;
        case NODE_BINOP:
            printf("BINOP: %s\n", node->op);
            print_ast(node->left, indent + 1);
            print_ast(node->right, indent + 1);
            break;
        case NODE_COMPARE:
            printf("COMPARE: %s\n", node->op);
            print_ast(node->left, indent + 1);
            print_ast(node->right, indent + 1);
            break;
        case NODE_NUMBER:
            printf("NUMBER: %s\n", node->value);
            break;
        case NODE_IDENT:
            printf("IDENT: %s\n", node->value);
            break;
    }
    print_ast(node->next, indent);
}
