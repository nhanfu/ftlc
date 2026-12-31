#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %u %ld %lu\n",INT32_MIN,UINT32_MAX,INT64_MIN,UINT64_MAX); printf("%d\n",(int)(2147483647u+1u)); printf("%d\n",-2147483648<0); printf("%d\n",(int)sizeof(2147483648)); printf("%d\n",(int)sizeof(0xffffffff)); printf("%d\n",0x80000000>0); printf("%d %d\n",010,0b101);
return 0;}
