#include <stdio.h>
struct N {
  int v;
  N(int x) : v(x) {}
};
N operator+(const N& a, const N& b) { return N(a.v + b.v); }
bool operator<(const N& a, const N& b) { return a.v < b.v; }
N& operator+=(N& a, const N& b) { a.v = a.v + b.v; return a; }
int main() {
  N a(2), b(5);
  N c = a + b;
  a += b;
  printf("%d %d %d\n", c.v, a.v, a < b);
  return 0;
}
