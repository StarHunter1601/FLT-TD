%{
    #include "tree.h"
    #include <stdlib.h>
%}

%%
[ \t]+          { }

"t"             { return TREE; }
"nil"           { return NIL; }
"insert"        {  return INSERT; }
"count"         {  return COUNT; }

[0-9]+          { yylval.ival = atoi(yytext); return NUMBER; }

[(),\n]         { return *yytext; }

%%