#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int x=6;
int main(void){
int a=x;printf("%d\n",((((((((a+1)*2-3)^4)|5)&0xff)+6)<<2)-(((a*a+a)*a+a)%7))*(((a>1)+(a<9))<<(a&3)));
return 0;}
