#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
double a[3][3]={{1,2,3},{4,5,6},{7,8,10}},b[3][3],c[3][3]={0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)b[i][j]=a[j][i];for(int i=0;i<3;i++)for(int j=0;j<3;j++)for(int k=0;k<3;k++)c[i][j]+=a[i][k]*b[k][j];for(int i=0;i<3;i++)printf("%g %g %g\n",c[i][0],c[i][1],c[i][2]);
return 0;}
