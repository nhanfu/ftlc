#include <stdio.h>
#include <string.h>
static int f(int n){char*p=__builtin_alloca(n);memset(p,1,n);return p[n-1];}
int main(void){long s=0;for(int i=0;i<200000;i++)s+=f(256);int big(int,int,int,int,int,int,int,int,int);printf("%ld\n",s);return 0;}
