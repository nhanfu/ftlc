#include <stdio.h>
#include <string.h>
#include <setjmp.h>

struct pt { int x, y; };

static int pick(int k, int a, int b) {
  switch (k) {
  case 0: return a + b;
  case 1: return a - b;
  case 2: return a * b;
  case 7: return b;
  default: return a;
  }
}

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static void isort(int *v, int n) {
  for (int i = 1; i < n; i++)
    for (int j = i; j > 0 && v[j - 1] > v[j]; j--)
      swap(&v[j - 1], &v[j]);
}

static int local_sum(int n) {
  int t[16];
  memset(t, 0, sizeof t);
  for (int i = 0; i < 16; i++) t[i] = i * n;
  int s = 0;
  for (int i = 0; i < 16; i++) s += t[i];
  return s;
}

static int move_pt(struct pt p, int d) {
  p.x += d;
  p.y -= d;
  return p.x * 100 + p.y;
}

static unsigned rng(unsigned *s) {
  *s = *s * 1103515245u + 12345u;
  return *s >> 16;
}

static double half(double x) {
  if (x < 0) return -x / 2;
  return x / 2;
}

static int early(int x) {
  if (x < 0) return -1;
  if (x == 0) return 0;
  while (x > 10) x /= 2;
  return x;
}

static void say(int x) { if (x & 1) return; printf("even %d\n", x); }

static int fact(int n) { return n < 2 ? 1 : n * fact(n - 1); }

__attribute__((noinline)) static int keep(int x) { return x + 1; }

__attribute__((weak)) int weakfn(int x) { return x * 3; }

static jmp_buf jb;
static void jump(int x) { if (x > 2) longjmp(jb, x); }

int apply(int (*f)(int), int x) { return f(x); }

__attribute__((noinline)) static void jumps(void) {
  int c = setjmp(jb);
  if (c == 0) {
    for (int i = 0; i < 10; i++) jump(i);
    printf("no jump\n");
  } else {
    printf("jumped %d\n", c);
  }
}

int main(void) {
  unsigned s = 1;
  int v[32];
  for (int i = 0; i < 32; i++) v[i] = (int)(rng(&s) % 1000);
  isort(v, 32);
  int acc = 0;
  for (int i = 0; i < 32; i++) acc = acc * 31 + v[i];
  printf("sorted %d %d %d\n", v[0], v[31], acc);
  for (int k = 0; k < 9; k++) printf("%d ", pick(k, 17, 5));
  printf("\n");
  for (int n = 0; n < 4; n++) printf("%d ", local_sum(n));
  printf("\n");
  struct pt p = {3, 40};
  int r = move_pt(p, 2);
  printf("%d %d %d\n", r, p.x, p.y);
  printf("%.2f %.2f\n", half(-5.0), half(9.0));
  for (int x = -2; x < 100; x += 13) printf("%d ", early(x));
  printf("\n");
  for (int x = 0; x < 6; x++) say(x);
  printf("%d %d %d\n", fact(5), keep(4), weakfn(7));
  printf("%d %d\n", apply(early, 55), apply(fact, 4));
  jumps();
  return 0;
}
