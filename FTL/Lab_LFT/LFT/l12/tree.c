#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

YYSTYPE yylval;

typedef struct _node{
    int key;
    struct _node *left;
    struct _node *right;
    int isLeaf;
}Node;

int symbol;

Node* T();
int E1(int inherited);
void E();

int yylex(void);

void print2DUtils(Node* p,int indent){
    if(p != NULL) {
        if(p->left) print2DUtils(p->left, indent+1);
        for(int i=0;i<indent;i++){
            printf("  ");
        }
        printf("%d\n",p->key);
        if(p->right) print2DUtils(p->right, indent+1);
    }
}
int max(int a,int b){
    if(a>b) return a;
    else    return b;
}
int nrNodes(Node* p){
    int pl=0,pr=0;
    if(p->left!=NULL)   pl=nrNodes(p->left);
    if(p->right!=NULL)   pr=nrNodes(p->right);
    return pl+pr+1;
}
void insertNode(Node* t,int leaf){
    if(leaf>t->key){
        if(t->right==NULL){
            Node* n=(Node*)malloc(sizeof(Node));
            n->key=leaf;
            n->left=NULL;
            n->right=NULL;
            t->right=n;
        }
        else    insertNode(t->right,leaf);
    }else{
        if(t->left==NULL){
            Node* n=(Node*)malloc(sizeof(Node));
            n->key=leaf;
            n->left=NULL;
            n->right=NULL;
            t->left=n;
        }
        else    insertNode(t->left,leaf);
    }
}
void next_symbol() {
    symbol = yylex();
}

void parser() {
    E();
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

Node* T() {
    if (symbol == TREE) {
        Node* n = (Node*) malloc(sizeof(Node));
        next_symbol();
        
        if (symbol == '(') {
            next_symbol();
            
            if (symbol == NUMBER) {
                n->key = yylval.ival;
                next_symbol();
                
                if (symbol == ',') {
                    next_symbol();
                    
                    n->left = T(); 
                    
                    if (symbol == ',') {
                        next_symbol();
                        n->right = T(); 
                        
                        if (symbol == ')') {
                            next_symbol();
                            return n;
                        } else {
                            printf("Error: missing closing )\n");
                            exit(1);
                        }
                    } else {
                        printf("Error: missing second comma\n");
                        exit(1);
                    }
                } else {
                    printf("Error: missing first comma\n");
                    exit(1);
                }
            } else {
                printf("Error: expected a NUMBER as the first argument\n");
                exit(1);
            }
        } else {
            printf("Error: expected ( after t\n");
            exit(1);
        }
    }
    else if (symbol == NIL) {
        next_symbol();
        return NULL;
    }
    
    printf("Unrecognised symbol: %d\n",symbol);
    exit(1);
}

void E() {
    switch (symbol)
    {
    case COUNT:
        next_symbol();
        Node* t=T();
        int l;
        if(t==NULL)  l=0;
        else l=nrNodes(t);
        printf("%d",l);
        break;
    case NUMBER:
        printf("%d\n",yylval.ival);
        break;
    case INSERT:
        next_symbol();
        int newNode=yylval.ival;
        next_symbol();
        Node* n=T();
        insertNode(n,newNode);
        print2DUtils(n,0);
        break;
    default:
        printf("symbol: %d\n",symbol);
        print2DUtils(T(),0);
        break;
    }
}//*/