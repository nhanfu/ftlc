#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{_Bool x:1;unsigned char y:2;};
int main(void){
struct B b={0}; b.x=4; b.y=3; printf("%d %d\n",b.x,b.y);
return 0;}
