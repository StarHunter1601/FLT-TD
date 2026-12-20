#include "simple.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "types.h"

nodeType* Z();
nodeType* E();
nodeType* T();
nodeType* C(nodeType* acc);
int yylex(void);

int  symbol;
int yylval;

void next_symbol(void) { symbol = yylex(); }

nodeType *con(int value) 
{ 
  nodeType *p; 
  
  /* allocate node */ 
  if ((p = malloc(sizeof(conNodeType))) == NULL) {
    printf("ERROR: out of memory");
    exit(-1);
  }
      /* copy information */ 
  p->type = typeCon; 
  p->con.value = value; 
  return p; 
} 

nodeType *var(int value) 
{ 
  nodeType *p; 
  
  /* allocate node */ 
  if ((p = malloc(sizeof(idNodeType))) == NULL) {
    printf("ERROR: out of memory");
    exit(-1);
  }
      /* copy information */ 
  p->type = typeId; 
  p->id.i = value; 
  return p; 
}

nodeType *opr(int oper, int nops, ...) 
{ 
  va_list ap; 
  nodeType *p; 
  size_t size; 
  int i; 

  /* allocate node */ 
  size = sizeof(oprNodeType) + (nops - 1) * sizeof(nodeType*); 
  if ((p = malloc(size)) == NULL){
    printf("ERROR: out of memory");
    exit(-1);
  }
  /* copy information */
  p->type = typeOpr; 
  p->opr.oper = oper; 
  p->opr.nops = nops; 
  va_start(ap, nops); 
  for (i = 0; i < nops; i++) 
    p->opr.op[i] = va_arg(ap, nodeType*); 
  va_end(ap); 
  
  return p; 
}

void  parse(){
    ex(E());
    if(symbol!='\n'){
        printf("ERROR: missing '\n'");
        exit(-1);
    }
}

nodeType* Z(void) {
    return E();
}

nodeType* E(){
    if(symbol==WHILE){
        next_symbol();
        if(symbol!='('){
            printf("Ilegal while. Missing '('");
            exit(-1);
        }

        next_symbol();
        nodeType* cond=E();

        if(symbol!=')'){
            printf("Ilegal while. Missing ')'");
            exit(-1);
        }

        next_symbol();
        return opr(WHILE,2,cond,E());
    }else if(symbol==IF){
        next_symbol();
        if(symbol!='('){
            printf("Ilegal if. Missing '('");
            exit(-1);
        }

        next_symbol();
        nodeType* cond=E();

        if(symbol!=')'){
            printf("Ilegal if. Missing ')'");
            exit(-1);
        }

        next_symbol();
        nodeType* res=E();

        if(symbol==ELSE){
            next_symbol();
            return opr(IF,3,cond,res,E());
        }
        return opr(IF,2,cond,res);
    }
    return C(T());
}

nodeType* C(nodeType* acc){
    if(symbol==')' || symbol=='\n' || symbol==ELSE){
        return acc;
    }else if(symbol=='+'){
        next_symbol();
        return C(opr('+',2,acc,T()));
    }else if(symbol=='='){
        if(acc->type != typeId){
            printf("Invalid assignment. Left side must be a variable");
            exit(-1);
        }
        next_symbol();
        nodeType* expr = E();
        if(expr->type == typeOpr && expr->opr.oper == '='){
            printf("Invalid assignment. Chained assignment is not allowed");
            exit(-1);
        }
        return opr('=',2,acc,expr);
    }
    printf("ERROR: wrong ending char");
    exit(-1);
}

nodeType* T(){
    nodeType* t;
    if(symbol==NUMBER){
        t=con(yylval);
        next_symbol();
        return t;
    }else if(symbol=='('){
        next_symbol();
        t=E();
        if(symbol==')'){
            next_symbol();
        }else{
            printf("ERROR: missing ')'");
            exit(-1);
        }
        return t;
    }else if(symbol==VAR){
        t=var(yylval);
        next_symbol();
        return t;
    }else{
        printf("ERROR: unrecognised character %d",symbol);
        exit(-1);
    }
}

int main(){
    next_symbol();
    ex(Z());
    return 0;
}