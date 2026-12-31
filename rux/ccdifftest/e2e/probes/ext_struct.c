#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
div_t d=div(17,5);ldiv_t l=ldiv(-17,5);printf("%d %d %ld %ld\n",d.quot,d.rem,l.quot,l.rem);
return 0;}
