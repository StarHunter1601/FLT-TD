%{
    #include "y.tab.h"
%}
%%
[0-9]+ {yylval.ival = atoi(yytext); return NUMBER;}
[Y] {return VAR;}
[ \t]+          { /* Ignore spaces and tabs */ }
"+" {return '+';}
"-" {return '-';}
"*" {return '*';}
"^" {return '^';}

[(),\n\[\]] return *yytext;
