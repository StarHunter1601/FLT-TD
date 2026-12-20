%{
    #include <stdio.h>
    #include <stdlib.h> 

    void init();
    void print_poly(int* poly);
    void addPoly(int* p1,int* p2,int* pr);
    void subPoly(int* p1,int* p2,int* pr);
    void copyPoly(int* ps,int* pr);
    int yylex(void);
    void yyerror(const char *s);
%}
%union{
    int array[10];
    int ival;
}
%token <ival> NUMBER
%token VAR
%type <array> expr monom
%left '+' '-'

%%
file: file expr '\n' {print_poly($2);}
    | file '\n' 
    | /* empty*/
    ;
expr: expr '+' expr    { init($$); addPoly($1, $3, $$); }
    | expr '-' expr    { init($$); subPoly($1, $3, $$);  }
    | '(' expr ')'     { init($$); copyPoly($2, $$); }
    | monom 
    ;

monom: NUMBER '*' VAR '^' NUMBER { init($$); $$[$5] = $1; }
     | VAR '^' NUMBER            { init($$); $$[$3] = 1; }
     | NUMBER '*' VAR            { init($$); $$[1] = $1; }
     | VAR                       { init($$); $$[1] = 1; }
     | NUMBER                    { init($$); $$[0] = $1; }
     ;      

%%

/*int* init() {
    int* cr = (int*) calloc(10, sizeof(int));
    if (!cr) exit(1);
    return cr;
}*/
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