#include <stdio.h>
int f(int x) { return 1; }
int f(double x) { return 2; }
int f(int x, int y) { return 3; }
struct O {
  int v;
  O() : v(0) { printf("O0\n"); }
  O(int a) : v(a) { printf("O1 %d\n", v); }
  O(int a, int b) : v(a + b) { printf("O2 %d\n", v); }
  int m(int x) { return v + x; }
  int m(int x, int y) { return v + x + y; }
};
int main() {
  O a;
  O b(4);
  O c(2, 3);
  printf("%d %d %d %d %d %d\n", f(1), f(1.5), f(1, 2), a.m(1), b.m(1, 2), c.v);
  return 0;
}
