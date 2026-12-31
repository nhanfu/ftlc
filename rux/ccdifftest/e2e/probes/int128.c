#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d\n",(int)sizeof(__int128)); unsigned __int128 x=(unsigned __int128)0xffffffffffffffffUL*3; printf("%lx\n",(unsigned long)(x>>64));
return 0;}
