#include <stdbool.h>
int f(int x) { bool b = x > 0; return b ? 1 : 0; }
int main(void) {
  bool a = 5;
  bool b = false;
  int x = a + b;
  return f(x) + (a ? 1 : 0);
}
