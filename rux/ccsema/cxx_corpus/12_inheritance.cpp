#include <stdio.h>
struct B { int x; B():x(1){printf("B0\n");} ~B(){printf("~B\n");} int val() const { return x; } void set(int v){x=v;} };
struct D : B { int y; D(int b):y(b){printf("D%d\n", y);} ~D(){printf("~D\n");} int sum(){ set(y+1); return val() + y; } };
int main(){ D d(4); printf("%d\n", d.sum()); B &r = d; printf("%d\n", r.val()); return 0; }
