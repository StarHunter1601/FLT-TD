%{
#include <cstdlib>
#define NUMBER 256
#define IF     257
#define ELSE   258
int yylval;
%}

%option noyywrap

%%

[ \t\r]+      { /* skip whitespace */ }
\n              { return 0; }
"if"            { return IF; }
"else"          { return ELSE; }
[0-9]+          { yylval = atoi(yytext); return NUMBER; }
[-+*/%(){}=]    { return *yytext; }

%%

