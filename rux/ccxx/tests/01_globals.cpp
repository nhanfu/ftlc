#include <stdio.h>
int plain;
int seven = 7;
int minus = -3;
long big = 1234567;
int twice(int x) { return x + x; }
int dyn = twice(21);
struct Box {
  int v;
  Box(int a) : v(a) { printf("make %d\n", v); }
  ~Box() { printf("drop %d\n", v); }
};
Box first(1);
Box second(2);
namespace N {
int inner = 11;
}
int main() {
  plain += 2;
  printf("%d %d %d %ld %d %d\n", plain, seven, minus, big, dyn, N::inner);
  printf("%d %d\n", first.v, second.v);
  return 0;
}
