#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
signed char a(int x){return x;}unsigned char b(int x){return x;}short c(int x){return x;}unsigned short d(int x){return x;}
int main(void){
printf("%d %d %d %u\n",a(300),b(-1),c(70000),(unsigned)d(-1)); int(*f)(int)=0; signed char(*g)(int)=a; printf("%d\n",g(200));
return 0;}
