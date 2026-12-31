#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
struct B{long a[5];};struct B m(int x){struct B b;for(int i=0;i<5;i++)b.a[i]=x+i;return b;}struct B f(struct B b){b.a[0]+=b.a[4];b.a[4]*=2;return b;}struct B add(struct B x,struct B y){for(int i=0;i<5;i++)x.a[i]+=y.a[i];return x;}
int main(void){
struct B b=f(f(f(m(1)))); printf("%ld %ld\n",b.a[0],b.a[4]); struct B c=add(m(1),f(m(2))); printf("%ld\n",c.a[3]);
return 0;}
