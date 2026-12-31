#include <stdio.h>
struct C { int v; C():v(1){} C(int x):v(x){} ~C(){printf("~%d\n",v);} };
int main(){ int *p = new int; *p = 7; printf("%d\n", *p); delete p; C *q = new C; printf("%d\n", q->v); delete q; C *r = new C(9); printf("%d\n", r->v); delete r; return 0; }
