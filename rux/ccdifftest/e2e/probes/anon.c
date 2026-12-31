#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct A{int x;union{unsigned u;unsigned char b[4];};struct{int k;};};
int main(void){
struct A a={.x=1}; a.u=0x01020304; a.k=5; printf("%d %d %d\n",a.b[0],a.x,a.k); a.b[1]=9; printf("%x\n",a.u);
return 0;}
