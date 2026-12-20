%{
    #include "y.tab.h"
%}


%%

[ \t]+          { }

"t"             { return t; }
"nil"           { return nil; }
"COUNT"         { return COUNT; }

[0-9]+          { yylval.ival = atoi(yytext); return NUMBER; }

[(),\n]         { return *yytext; }

%%