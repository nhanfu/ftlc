#include <stdio.h>
static int helper(int x) { return x; }
static int helper2(int x) { return x; }
int f(int a, int b) {
  int unused = 3;
  int n = 0;
  if (a = b) n = 1;
  n = n;
  switch (a) {
    case 1: n++;
    case 2: n += 2; break;
    default: break;
  }
  if (a && a) return 1; else if (b) n = 2; else if (b) n = 3;
  if (a > 0) { n++; } else { n++; }
  return n;
  n = 4;
}
int g(int a) { if (a) return 1; }
int main(void) { return f(1, 2) + g(1); }
