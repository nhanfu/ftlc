#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int x){switch(x){case -(unsigned char)1:return 1;case 255:return 2;}return 3;}
int main(void){
printf("%d %d\n",f(-1),f(255));
return 0;}
