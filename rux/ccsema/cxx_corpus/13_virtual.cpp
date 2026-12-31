#include <stdio.h>
struct B { int x; virtual int f(){return x+1;} B(int a):x(a){} virtual ~B(){printf("~B%d\n",x);} };
struct D : B { int f() override {return x*2;} D(int a):B(a){} ~D() override {printf("~D\n");} };
int main(){ D d(3); printf("%d\n", d.f()); B &r=d; printf("%d\n", r.f()); return 0; }
