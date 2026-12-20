#include "list.h"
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

Node* T();
int E1(int inherited);
void E();

int yylex(void);

void printList(Node* l){
    printf("%d ",l->key);
    if(l->next==NULL){
        printf("\n");
        return;
    }else{
        printList(l->next);
    }
}
int max(int a,int b){
    if(a>b) return a;
    else    return b;
}
Node* take(Node* n,int cnt){
    if (n == NULL || cnt <= 0) {
        return NULL;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = n->key;
    newNode->next = take(n->next, cnt - 1);
    return newNode;
}
Node* drop(Node* n,int cnt){
    if (n == NULL) {
        return NULL;
    }
    if(cnt>0){
        return drop(n->next,cnt-1);
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = n->key;
    newNode->next = n->next;
    return newNode;
}
Node* cons(int k,Node *l){
    Node* r=(Node*) malloc(sizeof(Node));
    r->key=k;
    r->next=l;
    return r;
}
Node* concat(Node *l,Node *r){
    Node *c=l;
    while(c->next!=NULL){
        c=c->next;
    }
    c->next=r;
    return l;
}
int nrNodes(Node* p){
    int n;
    if(p->next!=NULL)   n=nrNodes(p->next);
    return n+1;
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
    if(symbol==NUMBER){
        Node* n=(Node*) malloc(sizeof(Node));
        n->key=yylval.ival;
        next_symbol();
        if(symbol==BREAK){
            next_symbol();
            n->next=T();
            return n;
        }else if(symbol==LISTEND){
            n->next=NULL;
            return n;
        }else{
            printf("Unrecognised symbol inside: %d\n",symbol);
        }

    }
    
    printf("Unrecognised symbol: %d\n",symbol);
    exit(1);
}

void E() {
    switch (symbol)
    {
    case CONCAT:
        next_symbol();
        if(symbol!=LISTBEGIN)   {
            printf("Input the list");
            exit(-1);
        }
        next_symbol();
        Node* l1=T();
        next_symbol();
        if(symbol!=LISTBEGIN)   {
            printf("Input the list");
            exit(-1);
        }
        next_symbol();
        Node * l2=T(); 
        printList(concat(l1,l2));
        break;
    case NUMBER:
        int k=yylval.ival;
        next_symbol();
        if(symbol==CONS){
            next_symbol();
            if(symbol==LISTBEGIN){
                next_symbol();
                Node* l=T();
                printList(cons(k,l));
            }
        }else{
            printf("%d\n",k);
        }
        break;
    case TAKE:
        next_symbol();
        if(symbol!=LISTBEGIN)   {
            printf("Input the list");
            exit(-1);
        }
        next_symbol();
        Node* t1=T();
        next_symbol();
        int n1=yylval.ival;
        printList(take(t1,n1));
        break;
    case DROP:
        next_symbol();
        if(symbol!=LISTBEGIN)   {
            printf("Input the list");
            exit(-1);
        }
        next_symbol();
        Node* t2=T();
        next_symbol();
        int n2=yylval.ival;
        printList(drop(t2,n2));
        break;
    case LISTBEGIN:
        next_symbol();
        printList(T());
        break;    
    default:
        printf("symbol: %d\n",symbol);
        break;
    }
}//*/