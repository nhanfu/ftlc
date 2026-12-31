#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
static int ad(int a,int b){return a+b;}static int su(int a,int b){return a-b;}static int mu(int a,int b){return a*b;}int(*t[3])(int,int)={ad,su,mu};struct{int k;int(*f)(int,int);}o={1,su};
int main(void){
for(int i=0;i<3;i++)printf("%d ",t[i](7,3)); printf("%d\n",o.f(1,2));
return 0;}
