#include <stdio.h>
static int f(int n){ int a[n]; static int s; static const char *t = "hi"; a[0] = ++s; return a[0] + t[0]; }
static int g(int n){ int a[n][n]; static int s = 5; a[1][1] = s++; return a[1][1]; }
int main(void){ printf("%d %d %d %d\n", f(3), f(3), g(2), g(2)); return 0; }
