%{
    #include "y.tab.h"
%}
%%
[0-9]+ {yylval.str = strdup(yytext); return NUMBER;}
[a-z]+ {yylval.str = strdup(yytext); return VAL;}


[-+*/()'\n] return *yytext;
