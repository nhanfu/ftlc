#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int c(void){static int n=5;static int a[3]={1,2};n+=a[1]++;return n;}int d(void){static const char*s="abc";static struct{int x;char*p;}q={3,"zz"};return s[1]+q.x+q.p[0];}
int main(void){
for(int i=0;i<3;i++)printf("%d ",c()); printf("%d\n",d());
return 0;}
