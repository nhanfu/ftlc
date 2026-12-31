#include <stdio.h>
struct S {
  int id;
  S() : id(0) { printf("S0\n"); }
  S(int i) : id(i) { printf("S%d\n", id); }
  ~S() { printf("~S%d\n", id); }
  int get() const { return id; }
};
void f(int n) {
  S a(1);
  for (int i = 0; i < n; i++) {
    S b(i + 2);
    if (i == 0) continue;
    S c(9);
    if (i == 1) break;
  }
  if (n > 0) { S d(4); }
  printf("end\n");
}
int main() {
  f(2);
  S e;
  printf("%d\n", e.get());
  return 0;
}
