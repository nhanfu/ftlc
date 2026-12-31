#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int main(void){
int a[5000]; for(int i=0;i<5000;i++)a[i]=i; long s=0; for(int i=0;i<5000;i+=3)s+=a[i]; printf("%ld\n",s); char b[100000]; memset(b,1,sizeof b); printf("%d\n",b[99999]);
return 0;}
