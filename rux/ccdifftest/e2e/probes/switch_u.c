#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(unsigned x){switch(x){case 4000000000u:return 1;case 5:return 2;default:return 0;}}int g(unsigned char c){switch(c){case 200:return 1;case -56:return 2;}return 0;}int h(char c){switch(c){case -1:return 7;case 255:return 8;}return 0;}
int main(void){
printf("%d %d %d\n",f(4000000000u),f(5),g(200)); printf("%d\n",h((char)-1));
return 0;}
