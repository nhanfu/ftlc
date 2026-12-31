#include <stdio.h>
namespace A {
  int g = 2;
  int f(int x) { return x + g; }
  namespace B {
    int h = 5;
    int f(int x, int y) { return x + y + h; }
  }
}
namespace A {
  int g2 = 7;
  int h2(int x) { return x + g2; }
}
using namespace A;
int main() {
  printf("%d %d %d %d %d %d\n", A::f(1), A::B::f(1, 2), g, A::g2, A::B::h, h2(3));
  return 0;
}
