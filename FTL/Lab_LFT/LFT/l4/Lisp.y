%token CAR CDR APPEND CONS LAST
%token <ival> NUMBER
%{#include <stdio.h>
  #include <stdlib.h> 

    typedef struct _node {
        int key;
        struct _node *next;
    } node;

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
%type <ival> i_form i_command
%type <list> l_form l_command enum

%%
file: file form '\n'
    | file '\n'
    | /* empty*/
    ;

form: i_form
    {printf("%d\n",$1);}
    | l_form {print_list($1);}

i_form: '(' i_command ')' {$$=$2;}
        | NUMBER //{$$=$1;}

l_form: '(' l_command ')' {$$=$2;}
        | '\'' '(' enum ')' {$$=$3;}
        ;
i_command: CAR l_form {$$=$2->key;}
            | LAST l_form {
                node *curr = $2;
                if (curr == NULL) {
                    $$ = 0; // Standard behavior for empty list
                } else {
                    while (curr->next != NULL) {
                        curr = curr->next;
                    }
                    $$ = curr->key;
                }
            }
            | '+' i_form i_form {$$=$2+$3;}

l_command: CDR l_form {$$=$2 -> next;}
            | APPEND l_form l_form {$$=concat($2,$3);}
            |  CONS i_form l_form {$$=cons($2,$3);}

enum: NUMBER enum {$$=cons($1,$2);}
        | NUMBER {$$=cons($1,NULL);}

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
    printf("(");
    while(l->next!=NULL){
        printf("%d",l->key);
        l=l->next;
    }
    printf("%d",l->key);
    printf(")\n");
}
