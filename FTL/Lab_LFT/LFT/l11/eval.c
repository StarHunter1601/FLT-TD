#include "eval.h"
#include <stdio.h>
#include <stdlib.h>

YYSTYPE yylval;

int symbol;

int T();
int E1(int inherited);
int E();

int yylex(void);

int sum(int a, int b) {
    return a+b;
}

void next_symbol() {
    symbol = yylex();
}

void parser() {
    int result = E();
    printf("%d\n", result);
}

int main() {
    next_symbol();

    while (symbol != 0) {
        parser();
        if (symbol == '\n')
            next_symbol();
    }

    return 0;
}

int T() {
    if (symbol == NUMBER) {
        int val = yylval.ival;
        next_symbol();
        return val;
    }
    else if (symbol == '(') {
        next_symbol();
        int val = E();
        if (symbol != ')') {
            printf("Error: missing )\n");
            exit(1);
        }
        next_symbol();
        return val;
    }

    printf("Error: invalid token\n");
    exit(1);
}

int E1(int inherited) {
    if (symbol == '+') {
        next_symbol();
        return E1(inherited + T());
    }
    else if (symbol == '-') {
        next_symbol();
        return E1(inherited - T());
    }
    else {
        return inherited;   // ε
    }
}

int E() {
    return E1(T());
}