#ifndef POLY_H
#define POLY_H
#define NUMBER 256
#define PLUS 257
#define MINUS 258
#define COEF 259
#define POW 260
#define VAR 260
typedef union YYSTYPE {
    int ival;
    char sval[64];
} YYSTYPE;

extern YYSTYPE yylval;
#endif