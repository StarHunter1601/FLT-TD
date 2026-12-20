%{
    #include "y.tab.h"
%}
%%
[0-9]+ {yylval.ival = atoi(yytext); return NUMBER;}

"CAR" {return CAR;}
"CDR" {return CDR;}
"APPEND" {return APPEND;}
"CONS" {return CONS;}
"LAST" {return LAST;}
"REVERSE" {return LAST;}

[()'\n] return *yytext;

