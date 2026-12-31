#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
unsigned long f(int n,unsigned long a){if(!n)return a;return f(n-1,a*3+n);}int gcd(int a,int b){return b?gcd(b,a%b):a;}int cnt(int n){if(n==0)return 0;return 1+cnt(n-1);}
int main(void){
printf("%lu %d %d\n",f(100000,0),gcd(1071,462),cnt(50000));
return 0;}
