%{#include <stdio.h>
  #include <stdlib.h> 

    typedef struct _node {
        int key;
        struct _node *next;
    } node;

    node* take(node* n,int cnt);
    node* drop(node* n,int cnt);
    void lenght(node* n);
    node* cons(int k, node *l);
    node* concat(node *l, node *r);
    void print_list(node* l);
    node * reverse(node* l);
    int yylex(void);
    void yyerror(const char *s);
%}
%union{
    int ival;
    struct _node *list;
}
%token <ival> NUMBER TAKE DROP LEN
%type <list> expr  enum
%token <ival> PLUSPLUS
%left PLUSPLUS
%right ':'
%left TAKE DROP

%%
file: file expr '\n' {print_list($2);}
    | file '\n' 
    | /* empty*/
    ;
expr : expr PLUSPLUS expr   {$$=concat($1,$3);}
        | TAKE expr NUMBER  {$$=take($2,$3);}
        | DROP expr NUMBER  {$$=drop($2,$3);}
        | LEN expr {lenght($2);}
        | NUMBER ':' expr {$$=cons($1,$3);}
        //| '(' expr ')'
        | '[' enum ']'    {$$=$2;}
        ;

enum : NUMBER ',' enum  {$$=cons($1,$3);}
        | NUMBER {$$=cons($1,NULL);}
        ;       

%%

node* cons(int k,node *l){
    node* r=(node*) malloc(sizeof(node));
    r->key=k;
    r->next=l;
    return r;
}
node* concat(node *l,node *r){
    node *c=l;
    while(c->next!=NULL){
        c=c->next;
    }
    c->next=r;
    return l;
}
void print_list(node* l){
    if (l == NULL) {
        printf("()\n");
        return;
    }
    node* curr = l;
    printf("[");
    while (curr != NULL) {
        printf("%d", curr->key);
        if (curr->next != NULL) printf(", "); // Add commas between numbers
        curr = curr->next;
    }
    printf("]\n");
}

node* take(node* n,int cnt){
    if (n == NULL || cnt <= 0) {
        return NULL;
    }
    node* newNode = (node*)malloc(sizeof(node));
    newNode->key = n->key;
    newNode->next = take(n->next, cnt - 1);
    return newNode;
}
node* drop(node* n,int cnt){
    if (n == NULL) {
        return NULL;
    }
    if(cnt>0){
        return take(n->next,cnt-1);
    }
    node* newNode = (node*)malloc(sizeof(node));
    newNode->key = n->key;
    newNode->next = take(n->next, cnt);
    return newNode;
}
void lenght(node* l){
    int len=0;
    node* curr=l;
    while(curr!=NULL){
        len++;
        printf("%d",len);
        curr=curr->next;
    }
    printf("lenght: %d",len);
}