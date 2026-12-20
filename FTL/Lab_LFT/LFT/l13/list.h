#ifndef LIST_H
#define LIST_H
#define NUMBER 256
#define CONCAT 257
#define TAKE 258
#define DROP 259
#define LISTBEGIN 260
#define LISTEND 261
#define BREAK 262
#define CONS 263
typedef union YYSTYPE {
    int ival;
    char sval[64];
} YYSTYPE;

extern YYSTYPE yylval;
#endif
