#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct Q{int a;int b[3];struct{int x,y;}c;};
int main(void){
struct Q q={.b={[1]=5},.a=2,.c.y=7}; printf("%d %d %d %d %d\n",q.a,q.b[0],q.b[1],q.c.x,q.c.y); int a[]={[5]=1,2,[1]=9}; printf("%d %d %d\n",(int)(sizeof a/4),a[6],a[1]);
return 0;}
