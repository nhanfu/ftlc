#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>

int main(void){
printf("%d %d %c\n",isdigit(53)!=0,isalpha(53)!=0,toupper(97)); printf("%d %ld\n",atoi("-12x"),strtol("ff",0,16)); int a;char b[9]; printf("%d ",sscanf("12 ab","%d %8s",&a,b)); printf("%d %s\n",a,b);
return 0;}
