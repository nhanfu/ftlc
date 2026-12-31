#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{unsigned char x:3;signed char y:5;};
int main(void){
struct{struct B b[3];int k;}s={0};for(int i=0;i<3;i++){s.b[i].x=i+6;s.b[i].y=-i;}for(int i=0;i<3;i++)printf("%d %d ",s.b[i].x,s.b[i].y);printf("%d %d\n",s.k,(int)sizeof s);
return 0;}
