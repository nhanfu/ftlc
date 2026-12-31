#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*op2)(int, int);
typedef long (*oplong)(long, long);
typedef struct Pair { int a; int b; } Pair;
typedef Pair (*maker)(int, int);

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }
static int xorbit(int a, int b) { return a ^ b; }
static long lsum(long a, long b) { return a + b * 1000L; }
static long ldiff(long a, long b) { return a - b * 1000L; }
static Pair mkpair(int a, int b) { Pair p = {a, b}; return p; }

static op2 choose(int k) {
  switch (k) {
    case 0: return add;
    case 1: return sub;
    case 2: return mul;
    default: return xorbit;
  }
}

static op2 table[4] = {add, sub, mul, xorbit};
static oplong ltable[2] = {ldiff, lsum};
static maker mtab[1] = {mkpair};

static int run(int k, int a, int b) { return table[k](a, b); }

static int bigswitch(long x) {
  switch (x) {
    case 1: case 4: case 9: return 11;
    case 2: return 22;
    case 3: return 33;
    case 5: return 55;
    case 6: return 66;
    case 7: return 77;
    case 8: return 88;
    case 10: return 100;
    case -1: return -11;
    case -2: return -22;
    case 1000: return 1000;
    default: return -999;
  }
}

static int fall(int x) {
  int r = 0;
  switch (x) {
    case 0: r += 1;
    case 1: r += 2;
    case 2: r += 4; break;
    case 3: r += 8;
    default: r += 16;
  }
  return r;
}

static int nested(int a, int b) {
  switch (a) {
    case 0:
      switch (b) {
        case 0: return 0;
        case 1: return 1;
        default: return 2;
      }
    case 1:
      for (int i = 0; i < 3; i++) {
        switch (i) {
          case 0: b += 1; break;
          case 1: b *= 3; break;
          default: b -= 2;
        }
      }
      return b;
    default:
      if (b & 1) goto odd;
      return 10;
  }
odd:
  return 20;
}

static int cmp_int(const void *a, const void *b) {
  return *(const int *)a - *(const int *)b;
}

int main(void) {
  for (int k = 0; k < 4; k++) printf("%d %d %d\n", k, choose(k)(9, 4), run(k, 7, 3));
  op2 f = choose(2);
  op2 g = table[1];
  printf("ptr %d %d %d\n", (*f)(6, 7), g(10, 3), (f == mul) + (g == sub) * 2 + (f != g) * 4);
  oplong lf = ltable[1];
  printf("long %ld %ld\n", lf(123456789L, 7L), ltable[0](123456789L, 7L));
  Pair p = mtab[0](13, -5);
  printf("pair %d %d\n", p.a, p.b);
  maker mp = mkpair;
  printf("mp %d %d\n", mp(-8, 42).b, p.a);
  long xs[] = {-2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 1000};
  for (int i = 0; i < 14; i++) printf("%d ", bigswitch(xs[i]));
  printf("\n");
  for (int i = 0; i < 5; i++) printf("%d ", fall(i));
  printf("\n");
  printf("nested %d %d %d %d\n", nested(0, 0), nested(0, 1), nested(0, 7), nested(1, 2));
  printf("nested2 %d %d\n", nested(2, 0), nested(2, 1));
  int arr[8] = {9, -3, 7, 0, 5, 2, -8, 4};
  qsort(arr, 8, sizeof arr[0], cmp_int);
  for (int i = 0; i < 8; i++) printf("%d ", arr[i]);
  printf("\n");
  int (*cmpf)(const void *, const void *) = cmp_int;
  const int key = 5;
  int *found = bsearch(&key, arr, 8, sizeof arr[0], cmpf);
  printf("bsearch %d %ld\n", found ? *found : -1, (long)(found - arr));
  int (*libc_abs)(int) = abs;
  printf("libc %d %d\n", libc_abs(-77), (int (*)(int))abs(12));
  return 0;
}
