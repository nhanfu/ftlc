#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %d %d\n",(int)sizeof(-(char)1),(int)sizeof(-(short)1),(int)sizeof(~(char)1));
return 0;}
