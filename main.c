 #include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"

int main() {
    char source[4096] = "";
    char line[1024];

    printf("Mini Interpreter!\n");
    printf("Type your code, then type 'run' to execute:\n\n");

    while(1) {
        printf("> ");
        fgets(line, 1024, stdin);

        
        line[strcspn(line, "\n")] = '\0';

         
        if(strcmp(line, "run") == 0) {
            init_lexer(source);
            tokenize();
            ASTNode *tree = parse();
            interpret(tree);
            free_ast(tree);
            
            source[0] = '\0';
            printf("\n--- done ---\n\n");
        } else {
            
            strcat(source, line);
            strcat(source, " ");
        }
    }
    return 0;
}
