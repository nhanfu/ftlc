#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int od(int);int ev(int n){return n?od(n-1):1;}int od(int n){return n?ev(n-1):0;}int ack(int m,int n){return m==0?n+1:n==0?ack(m-1,1):ack(m-1,ack(m,n-1));}int fib(int n){return n<2?n:fib(n-1)+fib(n-2);}
int main(void){
printf("%d %d\n",ev(10),od(7)); printf("%d\n",ack(2,5)); printf("%d\n",fib(20));
return 0;}
