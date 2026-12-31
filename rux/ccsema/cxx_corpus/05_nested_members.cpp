#include <stdio.h>
struct Inner {
  int v;
  Inner() : v(5) { printf("I0\n"); }
  Inner(int a) : v(a) { printf("I%d\n", v); }
  ~Inner() { printf("~I%d\n", v); }
};
struct Outer {
  Inner i;
  int w;
  Outer(int a, int b) : i(a), w(b) { printf("O%d\n", w); }
  ~Outer() { printf("~O%d\n", w); }
};
struct Holder {
  Inner in;
};
int main() {
  Outer o(1, 2);
  { Holder h; }
  printf("%d\n", o.i.v + o.w);
  return 0;
}
