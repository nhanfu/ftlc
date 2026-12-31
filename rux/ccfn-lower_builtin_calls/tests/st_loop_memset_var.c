#include <string.h>
void fillv(char *p, int n, int c) {
  for (int i = 0; i < n; i++)
    memset(p + 8 * i, c, 100);
}
void straight(char *p) {
  memset(p, 0, 100);
}
int main(int argc, char **argv) {
  char b[800];
  fillv(b, argc, argv[0][0]);
  straight(b);
  return b[5];
}
