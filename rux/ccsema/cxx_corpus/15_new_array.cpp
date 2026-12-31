#include <stdio.h>
struct C { int v; C():v(0){printf("C\n");} C(int x):v(x){printf("C%d\n",v);} ~C(){printf("~%d\n",v);} };
int main(){ int *a = new int[3]; a[1] = 5; printf("%d\n", a[1]); delete[] a; C *b = new C[2]; b[1].v = 4; delete[] b; return 0; }
