#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int x){switch(x){case 0 ... 9:return 1;case 10 ... 20:return 2;default:return 3;}}
int main(void){
for(int i=0;i<30;i+=7)printf("%d",f(i)); puts("");
return 0;}
