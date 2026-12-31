#include <stddef.h>
#include <stdio.h>
_Static_assert(sizeof(int) == 4, "int");
static _Thread_local int tl;
static _Atomic int at;
static _Alignas(16) char buf16[32];
struct S { char c; _Alignas(8) int x; int y[3]; struct { int p, q; } in; };
static int sum(int a[static 3], int *restrict r) { return a[0] + *r; }
static int __attribute__((unused)) helper(int x __attribute__((unused))) { return 4; }
static int f(int x, int unused_attr __attribute__((unused)), int plain) {
  _Static_assert(sizeof(long) == 8, "long");
  __attribute__((unused)) int dead;
  int dead2 __attribute__((__unused__));
  int shown;
  switch (x) {
    case 0 ... 9: return 1;
    case 10 ... 20: return 2;
    default: return 3;
  }
}
static int g(void) {
  struct S s = { .y[1] = 5, .in.p = 2, .x = 1 };
  int a[8] = { [2] = 1, [5] = 2 };
  int w = 3;
  int z = _Generic(w, int: 1, default: 0);
  unsigned long al = _Alignof(struct S);
  size_t off = offsetof(struct S, y);
  size_t off2 = __builtin_offsetof(struct S, in.q);
  long long bc = __builtin_bit_cast(long long, 1.0);
  int tc = __builtin_types_compatible_p(int, long);
  int ce = __builtin_choose_expr(1, 2, 3.0);
  int n = 5;
  int vla[n];
  vla[0] = 1;
  printf("%s %s %s\n", w, z, al);
  printf("%s %s %s %s %s\n", off, off2, bc, tc, ce);
  printf("%s %d\n", s.in.p, (int)sizeof vla);
  __extension__ int ext = 1;
  __asm__ volatile("nop");
  return s.x + ext + vla[0];
}
int main(void) {
  static void *tab[] = { &&a, &&b };
  goto *tab[0];
a: return f(1, 2, 3);
b: return g();
}
