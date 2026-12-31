#include <stdio.h>
int &pick(int &a, int &b) { return a > b ? a : b; }
void swap(int &a, int &b) { int t = a; a = b; b = t; }
struct R {
  int &r;
  int v;
  R(int &x) : r(x), v(x) {}
  int get() const { return r + v; }
};
int main() {
  int a = 3;
  int b = 8;
  swap(a, b);
  pick(a, b) = 20;
  R obj(a);
  obj.r = 7;
  const int c = 5;
  const int &cr = c;
  printf("%d %d %d %d\n", a, b, obj.get(), cr);
  return 0;
}
