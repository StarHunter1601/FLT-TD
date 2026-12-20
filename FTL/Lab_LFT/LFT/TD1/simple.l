%{
    #include "simple.h"
    #include <stdlib.h>
%}

%%
[0-9]+          { yylval = atoi(yytext); return NUMBER; }
[a-z]          { yylval = yytext[0] - 'a'; return VAR; }

[\t]    {}

"while" {return WHILE;}
"if"    {return IF;}
"else"  {return ELSE;}

[()+*=\-\^,\n\/]   { return *yytext; }
%%
