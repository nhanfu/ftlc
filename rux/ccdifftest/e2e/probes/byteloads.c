#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
unsigned long le64(const unsigned char*p){unsigned long r=0;for(int i=7;i>=0;i--)r=r<<8|p[i];return r;}
int main(void){
unsigned char b[8]={1,2,0xf3,0xf4,5,6,7,0x88};printf("%x %x %lx\n",b[0]|b[1]<<8|b[2]<<16|(unsigned)b[3]<<24,b[3]|b[2]<<8|b[1]<<16|(unsigned)b[0]<<24,le64(b));printf("%d\n",(short)(b[2]|b[3]<<8));unsigned v=0xa1b2c3d4;b[0]=v;b[1]=v>>8;b[2]=v>>16;b[3]=v>>24;printf("%x\n",*(unsigned*)(void*)b);b[4]=v>>24;b[5]=v>>16;b[6]=v>>8;b[7]=v;printf("%x\n",*(unsigned*)(void*)(b+4));
return 0;}
