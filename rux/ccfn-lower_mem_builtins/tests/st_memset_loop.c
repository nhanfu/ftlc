#include <string.h>
char g[64];
void fill(int n, int c) {
  for (int i = 0; i < n; i++) memset(g + i, c + i, 16);
}
void fill_const(int n) {
  int i = 0;
  while (i < n) { memset(g, 7, 10); i++; }
}
int main(void) { fill(4, 9); fill_const(2); return g[3]; }
