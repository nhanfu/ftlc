#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
double x=1.5;
int main(void){
double a=x;int k=0;if(a>1)k|=1;if(a>=1.5)k|=2;if(a<1.5)k|=4;if(!(a==1.5))k|=8;if(a)k|=16;if(a!=1.5||a<0)k|=32;k|=(a>1&&a<2)<<6;double m=a>1?a:-a;printf("%d %g\n",k,m);float f=x;printf("%d%d%d\n",f==1.5f,f==1.5,f<x);
return 0;}
