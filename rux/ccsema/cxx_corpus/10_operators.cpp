#include <stdio.h>
struct V {
  int x;
  V(int a) : x(a) {}
  V operator+(const V& o) const { return V(x + o.x); }
  int operator[](int i) const { return x + i; }
  bool operator==(const V& o) const { return x == o.x; }
  V operator-() const { return V(-x); }
  int operator()(int k) const { return x * k; }
};
int main() {
  V a(3), b(4);
  V c = a + b;
  V d = -a;
  printf("%d %d %d %d %d\n", c.x, c[2], a == b, d.x, a(5));
  return 0;
}
