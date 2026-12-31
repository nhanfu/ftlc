#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
unsigned char a=200;signed char b=-56;unsigned short c=65531;
int main(void){
printf("%d%d%d%d%d%d\n",a<b,a==200,b==-56,(signed char)a==b,a>199,b<0);printf("%d%d\n",c>40000,c==(unsigned short)-5);if(a>100&&b<100)puts("k");a++;a+=60;printf("%d\n",a);while(b++<-50);printf("%d\n",b);
return 0;}
