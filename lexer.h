#ifndef LEXER_H
#define LEXER_H

typedef enum {
    // keywords
    TOK_INT,
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,
    TOK_PRINT,

    // identifiers and literals
    TOK_IDENT,
    TOK_NUMBER,
    TOK_STRING,
    

    // operators
    TOK_PLUS,
    TOK_MINUS,
    TOK_MULTIPLY,
    TOK_DIVIDE,

    // comparison
    TOK_EQ,
    TOK_EQEQ,
    TOK_LT,
    TOK_GT,

    // punctuation
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACES,
    TOK_RBRACES,
    TOK_SEMICOLON,
    TOK_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[64];
} Token;

extern Token tokens[256];
extern int token_count;

void init_lexer(char *source);
void next_token();
void tokenize();

#endif
