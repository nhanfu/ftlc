#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned char c=200; printf("%d %d %d\n",+c,-c,~c); char d=127; d=-d; printf("%d %d\n",d,-(-d)); printf("%d\n",- - 5); printf("%d\n",-(char)-128);
return 0;}
