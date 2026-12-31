#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
void sw(int*a,int*b){int t=*a;*a=*b;*b=t;}
int main(void){
int a=1,*p=&a;for(int i=0;i<3;i++){*p+=a;a*=2;}printf("%d\n",a);int b[2];int*q=b;*q++=a;*q=*(q-1)+1;printf("%d %d\n",b[0],b[1]);sw(&b[0],&b[1]);printf("%d %d\n",b[0],b[1]);
return 0;}
