#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
unsigned x=77;
int main(void){
unsigned a=x,b=a*3,c=b^a,d=c+7,e=d*b,f=e-c,g=f|a,h=g+e,i=h^d,j=i*c,k=j+f,l=k-g,m=l^h,n=m+i,o=n*j,q=o^k;for(int z=0;z<5;z++){a+=q;b^=a;c+=b;d^=c;e+=d;f^=e;g+=f;h^=g;i+=h;j^=i;k+=j;l^=k;m+=l;n^=m;o+=n;q^=o;}printf("%u\n",(unsigned)(a^b^c^d^e^f^g^h^i^j^k^l^m^n^o^q));
return 0;}
