%{
    #include <stdio.h>
    #include <stdlib.h> 
    #include <string.h>
    #define MAX 26

    typedef struct _line{
        int elems[MAX];
        int no_colums_used;
    }line;

    typedef struct _matr{
        line *rows[MAX];
        int no_rows_used;
    }matr;
    
    matr *mem[26];

    int yylex(void);
    void yyerror(const char *s);
    line* add_elem(int elem, line* l);
    matr* add_row(line *row, matr *m);
    void print_matr(matr *m);
    line* make_row(int elem);
    matr* make_matr(line *row);
    matr* add_matr(matr *m1, matr *m2);
    matr* sub_matr(matr *m1, matr *m2);
%}
%union{
    struct matr *matr;
    struct line *line;
    int ival;
}

%token <ival> NUMBER VAR
%type <matr> expr matrix
%type <line> row

%left '+' '-'
%right '*' '\''
%right UNARYMINUS

%%
file: file stmt '\n'//REPL
    | file '\n'
    | /* empty*/
    ;

stmt : VAR '=' matrix ';'   {mem[$1]=$3;}
 | expr ';' {print_matr($1);}
 ;
expr : expr '+' expr {$$=add_matr($1,$3);}
 | expr '-' expr //{$$=sub_matr($1,$3);}
 | VAR {$$=mem[$1];}
 ;
matrix : matrix '\n' row {$$=add_row($3,$1);}
 | row  {$$=make_matr($1);}
 ;
row : row NUMBER {$$=add_elem($2,$1);}
 | NUMBER   {$$=make_row($1);}
 ;

%%

line* add_elem(int elem,line*l){
    l->elems[(l->no_colums_used)++]=elem;
    return l;
}

matr* add_row(line *row,matr *m){
    m->rows[m->no_rows_used++]=row;
    return m;
}

void print_matr(matr *m){
    printf("MAT:\n");
    for(int i=0;i<m->no_rows_used;i++){
        for(int j=0;j<m->rows[i]->no_colums_used;j++){
            printf("%d ",m->rows[i]->elems[j]);
        }
        printf("\n");
    }
}
 line* make_row(int elem){
    line* r=(line*) malloc(sizeof(line));
    r->elems[0]=elem;
    r->no_colums_used=1;
    return r;
}
 matr* make_matr(line *row){
    matr* m=(matr*) malloc(sizeof(matr));
    m->rows[0]=row;
    m->no_rows_used=1;
    return m;
}
matr* add_matr(matr* m1,matr* m2){
    matr* m3=(matr*) malloc(sizeof(matr));
    m3->no_rows_used=0;
    for(int i=0;i<m1->no_rows_used;i++){
        m3->rows[i]=(line*) malloc(sizeof(line));
        m3->rows[i]->no_colums_used=m1->rows[i]->no_colums_used;
        for(int j=0;j<m1->rows[i]->no_colums_used;j++){
            m3->rows[i]->elems[j]=m1->rows[i]->elems[j]+m2->rows[i]->elems[j];
        }
        m3->no_rows_used++;
    }
    return m3;
}

matr* sub_matr(matr* m1,matr* m2){
    matr* m3=(matr*) malloc(sizeof(matr));
    m3->no_rows_used=0;
    for(int i=0;i<m1->no_rows_used;i++){
        m3->rows[i]=(line*) malloc(sizeof(line));
        m3->rows[i]->no_colums_used=m1->rows[i]->no_colums_used;
        for(int j=0;j<m1->rows[i]->no_colums_used;j++){
            m3->rows[i]->elems[j]=m1->rows[i]->elems[j]-m2->rows[i]->elems[j];
        }
        m3->no_rows_used++;
    }
    return m3;
}
