%{
    #include "list.h"
    #include <stdlib.h>
%}

%%
[ \t]+          { }
"["         {  return LISTBEGIN; }
"]"         {  return LISTEND; }
","         {  return BREAK; }
"concat"        {  return CONCAT; }
"take"      {  return TAKE; }
"drop"      {  return DROP; }
"++"        {return CONS; }

[0-9]+          { yylval.ival = atoi(yytext); return NUMBER; }

[()],\n]         { return *yytext; }

%%