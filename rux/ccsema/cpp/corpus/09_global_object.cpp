#include <stdio.h>
struct G {
  int v;
  G() : v(3) { printf("G%d\n", v); }
  ~G() { printf("~G%d\n", v); }
  int get() const { return v; }
};
G g;
int main() {
  printf("main %d\n", g.get());
  return 0;
}
