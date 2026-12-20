#ifndef TREE_H
#define TREE_H
#define NUMBER 256
#define TREE 257
#define NIL 258
#define INSERT 259
#define COUNT 260
typedef union YYSTYPE {
    int ival;
    char sval[64];
} YYSTYPE;

extern YYSTYPE yylval;
#endif
