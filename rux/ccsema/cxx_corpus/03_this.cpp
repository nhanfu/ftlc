#include <stdio.h>
struct Acc {
  int v;
  void add(int x) { v = v + x; }
  void twice() { this->add(this->v); }
  int get() const { return (*this).v; }
};
int main() {
  Acc a;
  a.v = 0;
  a.add(2);
  a.twice();
  printf("%d\n", a.get());
  return 0;
}
