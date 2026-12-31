#include <stdio.h>
/* a label in front of the body of if / else / while / switch: the statement after the label is the body */
static int f(int a) { int n = 0; if (a) L: n += 10; n += 1; if (n > 100) goto L; return n; }
static int g(int a) { if (a) M: return 5; if (a > 100) goto M; return 6; }
static int h(int a) { int n = 0; if (a) n = 1; else E: n = 2; if (n > 100) goto E; return n; }
int main(void) { printf("%d %d  %d %d  %d %d\n", f(0), f(1), g(0), g(1), h(0), h(1)); return 0; }
