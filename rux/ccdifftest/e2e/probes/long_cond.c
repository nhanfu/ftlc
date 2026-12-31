#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
long a=1L<<40;if(a)puts("t");printf("%d %d\n",!a,a&&1);int r=a?1:2;printf("%d\n",r);while(a>>=20)printf("%ld ",a);puts("");unsigned long m=1UL<<63;if(m&(1UL<<63))puts("m");printf("%d\n",(m!=0)+(int)(m>>63));
return 0;}
