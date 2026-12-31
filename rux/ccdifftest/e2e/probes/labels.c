#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int i=0;a:if(i++<3)goto a;{goto b;}printf("no");b:printf("%d\n",i);switch(i){case 4:goto c;default:puts("d");}c:puts("e");
return 0;}
