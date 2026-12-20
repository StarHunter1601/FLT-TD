%{
    #include <stdio.h>
    #include <stdlib.h> 
    #include <string.h>

    typedef struct _node{
        int key;
        struct _node *left,*right;
    }node;

    node* make_node(int k,node* l,node* r);
    void print2DUtils(node* node,int indent);

    void yyerror(const char *s);
    int yylex(void);
%}
%union{
    struct _node *btree;
    int ival;
}

%token <ival> NUMBER VAR t nil COUNT 
%type <btree> tree t_expr 
%type <ival> i_expr

%left '+' '-'
%right '*' '\''
%right UNARYMINUS

%%
file: file expr '\n'
    | file '\n'
    | /* empty*/
    ;
expr : i_expr
    | t_expr {print2DUtils($1,0);}
    ;
i_expr : COUNT '(' t_expr ')' {$$=count($3);}
        | NUMBER;
t_expr : tree
        ;
tree : t '(' NUMBER ',' tree ',' tree ')'   { $$=make_node($3,$5,$7);}
 | nil { $$=NULL; }
 ;

%%

 node* make_node(int k, node* l, node*r){
    node* n=(node*)malloc(sizeof(node*));
    n->key=k;
    n->left=l;
    n->right=r;
    return n;
}
void print2DUtils( node* p,int indent){
    if(p != NULL) {
        if(p->left) print2DUtils(p->left, indent+1);
        for(int i=0;i<indent;i++){
            printf(" ");
        }
        printf("%d\n",p->key);
        if(p->right) print2DUtils(p->right, indent+1);
    }
}
int count(node* node){
    printf("Node %d\n",node->key);
    if(node==NULL){
        printf("NULL node");
        return 0;
    }
    int countL=0,countR=0;
    if(node->left)   countL=count(node->left);
    if(node->right)  countR=count(node->right);
    printf("Exiting node %d",node->key);
    return countL + countR +1;
}


