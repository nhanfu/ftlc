#include <stdio.h>
int run(const char *s) {
  static void *tab[] = { &&op_add, &&op_mul, &&op_end };
  int acc = 1;
  const char *p = s;
  goto *tab[*p == '+' ? 0 : *p == '*' ? 1 : 2];
op_add:
  acc += 5; p++;
  goto *tab[*p == '+' ? 0 : *p == '*' ? 1 : 2];
op_mul:
  acc *= 3; p++;
  goto *tab[*p == '+' ? 0 : *p == '*' ? 1 : 2];
op_end:
  return acc;
}
int main(void) { printf("%d %d\n", run("+*"), run("*+")); return 0; }
