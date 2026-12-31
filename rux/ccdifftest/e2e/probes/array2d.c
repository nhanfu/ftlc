#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[3][4]={{1,2},{3,4,5},[2]={[3]=9}}; int s=0; for(int i=0;i<3;i++)for(int j=0;j<4;j++)s=s*3+a[i][j]; printf("%d %d %d\n",s,(int)sizeof a[1],(int)(&a[2][1]-&a[0][0])); int(*r)[4]=a+1; printf("%d %d\n",r[0][2],(*r)[1]); int t[2][3][2]={1,2,3,4,5,6,7}; printf("%d\n",t[1][0][0]);
return 0;}
