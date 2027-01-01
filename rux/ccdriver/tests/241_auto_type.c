// __auto_type takes the type of the initializer, arrays and functions decayed
#include <stdio.h>
static int sq(int x){return x*x;}
int main(void){__auto_type v=sq(7);__auto_type s="hello";__auto_type f=sq;int a[3]={1,2,3};__auto_type p=a;const __auto_type d=2.5;
printf("%d %zu %s %d %d %g %zu\n",v,sizeof v,s+1,f(3),p[2],d*2,sizeof p);return 0;}
