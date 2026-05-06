# Mini Interpreter
A programming language built from scratch in C!I took guidance from AI to understand concepts
like lexer, parser and interpreter theory.

## Features
- Integer variables
- Math operations + - * /
- If/else conditions
- While loops
- Print statement
- Interactive mode

## How to compile
gcc lexer.c parser.c interpreter.c main.c -o mini_interpreter.exe -std=c99

## How to run
mini_interpreter.exe

## Example
int x = 5;
int y = 3;
print x + y;
→ outputs 8
