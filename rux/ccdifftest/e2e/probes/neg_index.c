#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[5]={1,2,3,4,5}; int*q=a+4; int i=-3; printf("%d %d\n",q[i],q[-1]); unsigned char u=2; printf("%d\n",*(q-u));
return 0;}
