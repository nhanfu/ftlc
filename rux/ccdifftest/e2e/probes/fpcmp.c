#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int a(int x){return x+1;}int b(int x){return x+2;}
int main(void){
int(*f)(int)=a; printf("%d %d %d %d\n",f==a,f==b,f!=0,!f); f=0; printf("%d\n",f==0); void*v=(void*)a; int(*g)(int)=(int(*)(int))v; printf("%d\n",g(1)); printf("%d\n",(*g)(2)); printf("%d\n",(**a)(3));
return 0;}
