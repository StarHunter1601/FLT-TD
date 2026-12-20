%{
    #include "y.tab.h"
%}
%%
[0-9]+ {yylval.ival = atoi(yytext); return NUMBER;}

"take" {return TAKE;}
"drop" {return DROP;}
"++" {return PLUSPLUS;}
":" {return ':';}
"lenght "   {return LEN;}

[(),\n\[\]] return *yytext;
