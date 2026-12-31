#include <stdio.h>
struct B { int x; virtual int f(){return x;} B(int a):x(a){} virtual ~B(){printf("~B%d\n",x);} };
struct D : B { int f() override {return x*2;} D(int a):B(a){} ~D() override {printf("~D\n");} };
int main(){ D d(3); B *p=&d; printf("%d\n", p->f()); B *q=new D(4); printf("%d\n", q->f()); delete q; return 0; }
