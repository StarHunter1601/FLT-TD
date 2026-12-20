#include <stdio.h>
#include "types.h"

#define WHILE 257
#define IF 258

static int lbl;

int ex(nodeType *p) {
    int lbl1, lbl2;

    if(!p) return 0;
    switch(p->type) {
        case typeCon:       
            printf("\tpush\t%d\n", p->con.value); 
            break;
        case typeId:        
            printf("\tpush\t%c\n", p->id.i + 'a'); 
            break;
        case typeOpr:
            switch(p->opr.oper) {
                case WHILE:
                    printf("L%03d:\n", lbl1 = lbl++);
                    ex(p->opr.op[0]);
                    printf("\tjz\tL%03d\n", lbl2 = lbl++);
                    ex(p->opr.op[1]);
                    printf("\tjmp\tL%03d\n", lbl1);
                    printf("L%03d:\n", lbl2);
                    break;
                case IF:
                    ex(p->opr.op[0]);
                    if (p->opr.nops > 2) {
                        /* if else */
                        printf("\tjz\tL%03d\n", lbl1 = lbl++);
                        ex(p->opr.op[1]);
                        printf("\tjmp\tL%03d\n", lbl2 = lbl++);
                        printf("L%03d:\n", lbl1);
                        ex(p->opr.op[2]);
                        printf("L%03d:\n", lbl2);
                    } else {
                        /* if */
                        printf("\tjz\tL%03d\n", lbl1 = lbl++);
                        ex(p->opr.op[1]);
                        printf("L%03d:\n", lbl1);
                    }
                    break;
                case '=':
                    ex(p->opr.op[1]);
                    printf("\tpop\t%c\n", p->opr.op[0]->id.i + 'a');
                    break;
                default:
                    ex(p->opr.op[0]);
                    ex(p->opr.op[1]);
                    printf("\tadd\n");
            }
    }
    return 0;
}
