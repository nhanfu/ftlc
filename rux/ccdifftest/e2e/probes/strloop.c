#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
char b[32];int n=0;for(const char*p="hello world";*p;p++)if(*p!=32)b[n++]=*p-32;b[n]=0;puts(b);int l=0,r=n-1;while(l<r){char t=b[l];b[l++]=b[r];b[r--]=t;}puts(b);unsigned h=5381;for(char*p=b;*p;)h=h*33^(unsigned char)*p++;printf("%u\n",h);
return 0;}
