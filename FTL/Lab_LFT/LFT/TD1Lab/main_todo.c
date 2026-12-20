/* 
 * Recursive-descent parser for the AST problem.
 *
 * The grammar:
 *
 *     E -> T '|' E | T          (alternation, right-recursive)
 *     T -> F T   | F            (concatenation, no operator)
 *     F -> P*    | P            
 *     P -> (E)   | letter
 *
 * You produce an AST where each operator becomes a node:
 *
 *     '|'  (alternation)
 *     '&'  (concatenation -- we invent this symbol since
 *                   the regex has no visible operator for it)
 *     '*'  (star, uses left child only)
 *     a..z leaves  (op holds the letter, children are NULL)
 *
 * The invariant that makes the whole thing work:
 *     Every parsing function returns with `symbol` pointing at
 *     the FIRST TOKEN AFTER whatever it consumed.
 */

#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

#define LETTER 256

// Lexer stuff
char yylval;              // the lexer writes the current letter here 
int  symbol;              // one token of lookahead                    

void next_symbol(void) { symbol = yylex(); }

// AST node 
typedef struct Node {
    char op;
    struct Node *left;
    struct Node *right;
} Node;

Node* makeNode(char op, Node* left, Node* right) {
    Node* n = malloc(sizeof(Node));
    if (!n) { fprintf(stderr, "out of memory\n"); exit(1); }
    n->op = op;
    n->left = left;
    n->right = right;
    return n;
}

Node* E(void);
Node* T(void);
Node* F(void);
Node* P(void);

/* 
 * TODO 1 -- P -> (E) | letter
 * 
 * - If symbol is '(':
 *       consume it, call E() to parse the inner expression,
 *       check that the next symbol is ')' and consume it,
 *       return the inner node (parens leave NO node in the AST).
 * - If symbol is LETTER:
 *       make a leaf node whose op is the current `yylval`,
 *       consume the letter, return the leaf.
 * - Otherwise: print an error and exit.
 */
Node* P(void) {
    if(symbol=='('){
        next_symbol();
        Node* n=E();
        if(symbol==')'){
            next_symbol();
            return n;
        }else{
            printf("ERROR: a parantesis is not closed");
            exit(-1);
        }
    }else if(symbol==LETTER){
        Node* n=makeNode(yylval,NULL,NULL);
        next_symbol();
        return n;
    }else{
        printf("ERROR: unrecognised symbol %c",symbol);
        exit(-1);
    }
}

/* 
 * TODO 2 -- F -> P* | P
 * 
 * - Parse a P.
 * - If the next symbol is '*':
 *      consume it and wrap the P in a '*' node, 
 *      star node will be the root, left = the P, right = NULL.
 * - Return the (possibly wrapped) node.
 */
Node* F(void) {
    Node* p=P();

    if(symbol=='*'){
        next_symbol();
        Node* n=makeNode('*',p,NULL);
        return n;
    }

    return p;
}

/* 
 * TODO 3 -- T -> F T | F     (concatenation, no visible operator)
 * 
 * Trick: there is no concatenation symbol. You detect "another F
 * is coming" by LOOKAHEAD -- only '(' and LETTER can start an F.
 *
 * - If symbol is '(' or LETTER:
 *     return a node with op='&', left=F(), right=T()  (right-recursive!)
 *   Otherwise:
 *       return left.
 *
 * Right-recursion matters: for "abc" the tree must be
 *     & (a, & (b, c))     NOT     & (& (a, b), c).
 */
Node* T(void) {
    Node* left = F();

    if (symbol == '(' || symbol == LETTER) {
        Node* right = T();
        return makeNode('&', left, right);
    }

    return left;
}

/* 
 * TODO 4 -- E -> T '|' E | T
 * 
 * - Parse a T into `left`.
 * - If symbol is '|':
 *       consume it, build a '|' node with left=T and right=E().
 *   Otherwise:
 *       return left.
 */
Node* E(void) {
    Node* left = T();

    if (symbol == '|') {
        next_symbol();
        Node* right = E();
        return makeNode('|', left, right);
    }

    return left;
}

// Pretty-print
void printTree(Node* node, int indent) {
    if (!node) return;
    if (node->right) printTree(node->right, indent + 4);
    for (int i = 0; i < indent; i++) printf(" ");
    printf("%c\n", node->op);
    if (node->left)  printTree(node->left,  indent + 4);
}

// Main already created
int main(void) {
    next_symbol();
    while (symbol == '\n') next_symbol(); //skip blank lines
    while (symbol != 0) {
        Node* root = E();
        printf("Parse tree:\n");
        printTree(root, 0);
        while (symbol == '\n') next_symbol(); //skip trailing newlines
    }
    return 0;
}
