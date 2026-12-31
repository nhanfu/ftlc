#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
unsigned char a=250; a+=10; a<<=1; a>>=1; a-=20; a/=3; a%=50; a|=0x81; a^=0xff; printf("%d\n",a); short s=30000; s+=s; printf("%d\n",s); signed char c=-1; c>>=1; c=(unsigned char)c>>1; printf("%d\n",c); int i=-17; i%=5; printf("%d\n",i); i=-17; i>>=2; printf("%d\n",i); long l=1; l<<=40; l-=1u; printf("%ld\n",l); unsigned u=1; u-=2L; printf("%u\n",u); i=5; i-=10u; printf("%d\n",i);
return 0;}
