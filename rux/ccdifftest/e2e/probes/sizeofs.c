#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %d %d %d %d %d\n",(int)sizeof(long double),(int)sizeof(void*),(int)sizeof"abc",(int)sizeof(int[3]),(int)sizeof(struct{char a;double b;}),(int)sizeof(char(*)[5]));
return 0;}
