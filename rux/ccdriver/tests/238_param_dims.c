// array parameters: restrict, static and const in the brackets, and a dimension naming an earlier parameter
#include <stdio.h>
int f(int n, int a[restrict n]){return a[n-1];}
int g(int a[static 2]){return a[1];}
int h(int a[const]){return a[0];}
int k(int n, int a[__restrict __restrict_arr 3]){return a[0]+n;}
int main(){int x[3]={1,2,3};printf("%d %d %d %d\n",f(3,x),g(x),h(x),k(1,x));return 0;}
