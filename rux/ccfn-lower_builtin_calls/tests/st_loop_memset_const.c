#include <string.h>
struct T { long v[9]; char name[40]; };
void clr(struct T *t, int n) {
  for (int i = 0; i < n; i++)
    memset(&t[i], 0, sizeof t[i]);
}
void fill(char *p, int n) {
  for (int i = 0; i < n; i++)
    memset(p + 8 * i, 'x', 100);
}
int main(int argc, char **argv) {
  struct T t[4];
  clr(t, argc);
  fill(t[0].name, argc);
  return (int)t[0].v[0] + t[0].name[3];
}
