#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
printf("%d %d %d %d\n",'\xff','\0','\377','ab'); printf("%d\n",(int)sizeof('a')); char c='\x80'; printf("%d %d\n",c,c<0);
return 0;}
