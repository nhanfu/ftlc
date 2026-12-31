#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
union U{unsigned i;unsigned char b[4];short s[2];};
int main(void){
union U u={.b={1,2,3,4}};printf("%x\n",u.i);u.s[1]=0x55aa;printf("%x %d\n",u.i,u.b[3]);union U*p=&u;p->i++;printf("%d\n",p->b[0]);printf("%d\n",(int)sizeof u);
return 0;}
