#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
static int A(int x){return x+1;}static int B(int x){return x*3;}
int main(void){
int(*f[2])(int)={A,B};int s=1;for(int i=0;i<6;i++)s=f[i&1](s);printf("%d\n",s);int(*g)(int)=s>5?A:B;printf("%d\n",g(1));
return 0;}
