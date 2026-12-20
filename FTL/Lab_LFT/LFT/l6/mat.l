%{
    #include "y.tab.h"
%}
%%
[A-Z]   { yylval.ival = yytext[0] - 'A'; return VAR; }
[0-9]+  { yylval.ival = atoi(yytext); return NUMBER; }

[;=\n+-] return *yytext;
