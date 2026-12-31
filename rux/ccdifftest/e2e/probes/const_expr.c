#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
enum{X=(1<<5)-1};
int main(void){
int a[(3>2)?4:5]; printf("%d %d\n",(int)sizeof a/4,X); enum{Q=sizeof(long)*3,R=-Q/5}; printf("%d %d\n",Q,R); static int z=(int)(3.9*2)+(1<<4|3)%5; printf("%d\n",z);
return 0;}
