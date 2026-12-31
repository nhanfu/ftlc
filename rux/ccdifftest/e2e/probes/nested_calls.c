#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int a,int b){return a*3-b;}
int main(void){
printf("%d\n",f(f(1,2),f(3,f(4,5)))); int i=0; printf("%d\n",f(i,1)+f(2,i));
return 0;}
