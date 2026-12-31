#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
enum E{A,B=5,C};
int main(void){
enum E e=B; printf("%d %d %d\n",e,C,(int)sizeof e); switch(e){case A:puts("a");break;case B:puts("b");}
return 0;}
