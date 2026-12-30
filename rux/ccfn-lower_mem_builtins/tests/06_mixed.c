#include <math.h>
#include <string.h>
struct T { long v[9]; char name[40]; };
long f(struct T *t, int n) {
  double s = pow(n, 2.0) + pow(n, 1.0) + pow(n, -1.0);
  for (int i = 0; i < n; i++) {
    memset(&t[i], 0, sizeof t[i]);
    memcpy(t[i].name, "hello", 6);
  }
  memmove(t->name, t->name + 1, 9);
  t->v[0] = (long)s;
  memcpy(t->name, t->name + 2, 4);
  return t->v[0] + t->name[1];
}
int main(int argc, char **argv) {
  struct T t[4];
  return (int)f(t, argc);
}
