#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
volatile double z=0; double n=z/z; printf("%d%d%d%d%d%d%d\n",n<1,n>1,n<=1,n>=1,n==n,n!=n,!(n<1)); if(n)puts("t"); if(!n)puts("f"); printf("%d %d\n",n&&1,n||0); float f=n; printf("%d%d\n",f==f,f!=f); int k=0; while(!(n<1)&&k<3)k++; printf("%d\n",k);
return 0;}
