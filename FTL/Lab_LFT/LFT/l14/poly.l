%{
    #include "poly.h"
    #include <stdlib.h>
%}
%%
[0-9]+ {yylval.ival = atoi(yytext); return NUMBER;}
[Y] {return VAR;}
[ \t]+          { /* Ignore spaces and tabs */ }
"+" {return PLUS;}
"-" {return MINUS;}
"*" {return COEF;}
"^" {return POW;}

[(),\n\[\]] return *yytext;
