#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

char *src;
int pos;
Token tokens[256];
int token_count;

void init_lexer(char *source){
    src = source;
    pos = 0;
    token_count = 0;
}

void next_token() {
    // skip whitespace
    while(isspace(src[pos])) {
        pos++;
    }

    char c = src[pos];  // current character

    if(c == '\0') {
        tokens[token_count].type = TOK_EOF;
        tokens[token_count].value[0] = '\0';
        token_count++;
    }
    else if(c == '+') {
        tokens[token_count].type = TOK_PLUS;
        tokens[token_count].value[0] = '+';
        token_count++;
        pos++;
    }
    else if (c == '-') {
        tokens[token_count].type = TOK_MINUS;
        tokens[token_count].value[0] = '-';
        token_count++;
        pos++;
    }
    else if(c == '*') {
        tokens[token_count].type = TOK_MULTIPLY;
        tokens[token_count].value[0] = '*';
        token_count++;
        pos++;
    }
    else if(c == '/') {
        tokens[token_count].type = TOK_DIVIDE;
        tokens[token_count].value[0] = '/';
        token_count++;
        pos++;
    }
    else if(c == '{') {
        tokens[token_count].type = TOK_LBRACES;
        tokens[token_count].value[0] = '{';
        token_count++;
        pos++;
    }
    else if(c == '}') {
        tokens[token_count].type = TOK_RBRACES;
        tokens[token_count].value[0] = '}';
        token_count++;
        pos++;
    }
    else if(c == '(') {
        tokens[token_count].type = TOK_LPAREN;
        tokens[token_count].value[0] = '(';
        token_count++;
        pos++;
    }
    else if(c == ')') {
        tokens[token_count].type = TOK_RPAREN;
        tokens[token_count].value[0] = ')';
        token_count++;
        pos++;
    }
    else if(c == '=') {
        if(src[pos + 1] == '=') {
            // it is ==
            tokens[token_count].type = TOK_EQEQ;
            tokens[token_count].value[0] = '=';
            tokens[token_count].value[1] = '=';
            tokens[token_count].value[2] = '\0';
            token_count++;
            pos += 2;  // move TWO positions forward
        } else {
            // it is just =
            tokens[token_count].type = TOK_EQ;
            tokens[token_count].value[0] = '=';
            tokens[token_count].value[2] = '\0';
            token_count++;
            pos++;
        }
    }
    else if(c == '<') {
        tokens[token_count].type = TOK_LT;
        tokens[token_count].value[0] = '<';
        token_count++;
        pos++;
    }
    else if(c == '>') {
        tokens[token_count].type = TOK_GT;
        tokens[token_count].value[0] = '>';
        token_count++;
        pos++;
    }
    else if(c == ';') {
        tokens[token_count].type = TOK_SEMICOLON;
        tokens[token_count].value[0] = ';';
        token_count++;
        pos++;
    }
    else if(isdigit(c)) {
        char buf[64];
        int i = 0;

        // keep collecting digits into buffer
        while(isdigit(src[pos])) {
            buf[i] = src[pos];
            i++;
            pos++;
        }

        // terminate the buffer as a proper string
        buf[i] = '\0';

        // store the token
        tokens[token_count].type = TOK_NUMBER;
        strcpy(tokens[token_count].value, buf);
        token_count++;
    }
    else if(isalpha(c)) {
        char buf[64];
        int i = 0;

        // collect whole word into buffer
        while(isalpha(src[pos]) || isdigit(src[pos])) {
            buf[i] = src[pos];
            i++;
            pos++;
        }

        buf[i] = '\0';

        if(strcmp(buf, "int") == 0) {
            tokens[token_count].type = TOK_INT;
        }
        else if(strcmp(buf, "if") == 0) {
            tokens[token_count].type = TOK_IF;
        }
        else if(strcmp(buf, "else") == 0) {
            tokens[token_count].type = TOK_ELSE;
        }
        else if(strcmp(buf, "while") == 0) {
            tokens[token_count].type = TOK_WHILE;
        }
        else if(strcmp(buf, "print") == 0) {
            tokens[token_count].type = TOK_PRINT;
        }
        else {
            // not a keyword? it is an identifier
            tokens[token_count].type = TOK_IDENT;
        }

        // store the actual word as value
        strcpy(tokens[token_count].value, buf);
        token_count++;
    }
}

void tokenize() {
    do {
        next_token();
    } while(tokens[token_count - 1].type != TOK_EOF);
}
