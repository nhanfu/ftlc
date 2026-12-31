#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int,const char*);int f(int a,const char*b){return a+b[0];}
int main(void){
printf("%d\n",f(2,"x"));
return 0;}
