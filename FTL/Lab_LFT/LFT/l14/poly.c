#include "poly.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

YYSTYPE yylval;

typedef struct _node{
    int key;
    struct _node *next;
    int isLeaf;
}Node;

int symbol;

void T(int res[]);
void E1(int acc[],int res[]);
void E(int res[]);

int yylex(void);

void init(int poly[]){
    for(int i=0;i<=9;i++){
        poly[i]=0;
    }
}
void print_poly(int* poly) {
    int first = 1;
    for(int i=9;i>=0;i--){
        printf("%d ",poly[i]);
    }
    printf("\n");
    for (int i = 9; i >= 0; i--) {
        if (poly[i] != 0) {
            if (!first && poly[i] > 0) printf(" + ");
            if (poly[i] < 0) printf(" - ");
            
            int abs_val = abs(poly[i]);
            
            if (i == 0) printf("%d", abs_val);
            else {
                if (abs_val != 1) printf("%d", abs_val);
                printf("y");
                if (i > 1) printf("^%d", i);
            }
            first = 0;
        }
    }
    if (first) printf("0");
    printf("\n");
}
void addPoly(int* p1,int* p2,int* pr){
    for(int i=0;i<=9;i++){
        pr[i]=p1[i]+p2[i];
    }
}
void subPoly(int* p1,int* p2,int* pr){
    for(int i=0;i<=9;i++){
        pr[i]=p1[i]-p2[i];
    }
}
void copyPoly(int* ps,int* pr){
    for(int i=0;i<=9;i++){
        pr[i]=ps[i];
    }
}

void next_symbol() {
    symbol = yylex();
}

void parser() {
    int e[10];
    init(e);
    E(e);
    print_poly(e);

    if(symbol!='\n')    exit(1);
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

void T(int res[]) {
    int poz = 0, val = 1;
    int has_number = 0;

    if (symbol == NUMBER) {
        val = yylval.ival;
        has_number = 1;
        next_symbol();
    }

    if (symbol == COEF) {
        next_symbol();
    }

    if (symbol == VAR) {
        poz = 1;
        next_symbol();
        
        if (symbol == POW) {
            next_symbol();
            if (symbol == NUMBER) {
                poz = yylval.ival;
                if (poz > 9) { 
                    printf("ERROR: power > 9\n");
                    exit(-1);
                }
                next_symbol();
            } else {
                printf("ERROR: Expected number after ^\n");
                exit(1);
            }
        }
    } else if (!has_number) {
        printf("Unrecognised symbol: %d\n", symbol);
        exit(1);
    }

    res[poz] = val;
}

void E1(int acc[],int res[]){
    if(symbol=='\n'){
        print_poly(acc);
        copyPoly(acc,res);
        return;
    }

    int sign = 1;
    if (symbol == PLUS) {
        next_symbol();
    } else if (symbol == MINUS) {
        sign = -1;
        next_symbol();
    } else {
        printf("ERROR: Expected '+' or '-'\n");
        exit(1);
    }

    int t[10];
    init(t);
    T(t);

    if (sign == -1) {
        for(int i = 0; i <= 9; i++) {
            t[i] = -t[i];
        }
    }

    int res1[10];
    addPoly(acc,t,acc);
    E1(acc,res);
}
void E(int res[]) {
    int sign=1;
    if (symbol == MINUS) {
        sign = -1;
        next_symbol();
    }

    int t[10];
    init(t);
    T(t);

    if (sign == -1) {
        for(int i = 0; i <= 9; i++) {
            t[i] = -t[i];
        }
    }
    E1(t,res);
}//*/