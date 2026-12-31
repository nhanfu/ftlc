#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
_Bool b=5; b+=3; printf("%d\n",b); b--; printf("%d\n",b); b=0.3; printf("%d\n",b); b=(void*)&b; printf("%d\n",b); _Bool a[3]={2,0,1}; printf("%d\n",a[0]+a[1]+a[2]); b=!b; printf("%d %d\n",b,~b); b++; b++; printf("%d\n",b); b=0x100; printf("%d\n",b); b^=1; printf("%d\n",b);
return 0;}
