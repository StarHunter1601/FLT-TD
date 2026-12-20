%{
    #include <stdio.h>
    #include <stdlib.h> 
    #include <string.h>
%}
%union{
    char *str;
}

%token <str> NUMBER VAL
%type <str> expr

%left '+' '-'
%right '*' '\''
%right UNARYMINUS

%%
file: file expr '\n' {printf("%s\n",$2);}
    | file '\n'
    | /* empty*/
    ;

expr: expr '+' expr {$$ = malloc (strlen($1)+strlen($3)+4); sprintf($$,"%s %s +",$1,$3); free($1); free($3);}
        | expr '-' expr {$$ = malloc (strlen($1)+strlen($3)+4); sprintf($$,"%s %s -",$1,$3); free($1); free($3);}
        | expr '*' expr {$$ = malloc (strlen($1)+strlen($3)+4); sprintf($$,"%s %s *",$1,$3); free($1); free($3);}
        | expr '\'' expr {$$ = malloc (strlen($1)+strlen($3)+4); sprintf($$,"%s %s *",$1,$3); free($1); free($3);}
        | '-' expr %prec UNARYMINUS {$$ = malloc (strlen($2)+4); sprintf($$,"-%s",$2); free($2);}
        | '(' expr ')' {$$=$2;}
        | VAL {$$=$1;}
        | NUMBER {$$=$1;}
        ;

%%
