#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int n,int a,int b){if(n==0)return a*10+b;return f(n-1,b,a+b);}
int main(void){
printf("%d\n",f(5,1,2));
return 0;}
