#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int f(int x[][3],int n){int s=0;for(int i=0;i<n;i++)s+=x[i][2];return s+sizeof(x[0]);}int g(int x[static 3]){return x[0]++ + x[0];}
int main(void){
int a[2][3]={{1,2,3},{4,5,6}}; printf("%d %d\n",f(a,2),g(a[1]));
return 0;}
