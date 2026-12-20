/* 
 *
 *     Element    eBNF         Explanation
 *     Option     [X]          if (symbol in FIRST(X)) X();
 *     Closure    X+           do { X(); } while (symbol in FIRST(X));
 *                X*           while (symbol in FIRST(X)) X();
 *     List       X || D       X(); while (symbol in FIRST(D)) { D(); X(); }
 * 
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

#define INTEGER 256

//Lexer stuff
int yylval;
int symbol;

void next_symbol(void) { symbol = yylex(); }

void Z(void);
int  E(void);
int  T(void);

/*
 * Z ::= E .
 *
 * The start symbol just wraps E. Print the result here. */

void Z(void) {
    printf("%d\n",E());
}

/* E ::= T ( '+' T )*               (same as E ::= T || '+')
 * 
 * List schema  X || D  with  X = T  and  D = '+':
 *     T();
 *     while (symbol in FIRST('+')) {   // i.e. symbol == '+'
 *         '+' ();                      // consume the plus
 *         T();                         // parse the next term
 *     }
 * Accumulate the sum as you go, return the result.
 */
int E(void) {
    int sum=T();
    while(symbol=='+'){
        next_symbol();
        sum+=T();
    }
    return sum;
}

/* T ::= i | '(' E ')' .
 *
 * Pure alternation. The two branches start with disjoint
 * terminals (INTEGER vs '('), so one token of lookahead picks
 * the branch unambiguously.
 */
int T(void) {
    if (symbol == INTEGER) {
        int s=yylval;
        next_symbol();
        return s;
    }
    if (symbol == '(') {
        //eat the '(', parse the inner expression, check for ')' (otherwise throw an error), return the value
        next_symbol();
        int val=E();
        if(symbol==')'){
            next_symbol();
            return val;
        }else{
            printf("ERROR: missing parantesis\n");
        }
    }
    // If you get here, the input is invalid. Print an error and exit.
    exit(-1);
}

int main(void) {
    next_symbol();
    while (symbol == '\n') next_symbol(); //skip blank lines
    while (symbol != 0) {
        Z(); //evaluate one line at a time
        while (symbol == '\n') next_symbol(); //skip the trailing newlines
    }
    return 0;
}
