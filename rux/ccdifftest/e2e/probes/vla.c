#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int n=5; int a[n]; for(int i=0;i<n;i++)a[i]=i*i; printf("%d %d\n",a[4],(int)sizeof a);
return 0;}
