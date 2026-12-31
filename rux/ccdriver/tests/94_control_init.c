#include <stdio.h>
#include <stddef.h>
#include <string.h>

struct Flags {
  unsigned a : 1;
  unsigned b : 6;
  unsigned c : 9;
};

union Num {
  int i;
  unsigned u;
  struct { short lo; short hi; } parts;
};

struct Flex {
  int n;
  int data[];
};

struct Anon {
  int tag;
  union {
    struct { int x, y; };
    struct { long z; };
  };
};

static int sum(int *p, int n) {
  int s = 0;
  for (int i = 0; i < n; i++) s += p[i];
  return s;
}

int main(void) {
  struct Flags f = {1, 42, 300};
  printf("flags %u %u %u %zu\n", f.a, f.b, f.c, sizeof f);
  f.b = (f.b + 20) & 63;
  printf("flags2 %u %u %u\n", f.a, f.b, f.c);
  union Num n;
  n.u = 0x12345678u;
  printf("num %d %04x %04x %zu\n", n.i, (unsigned short)n.parts.lo, (unsigned short)n.parts.hi, sizeof n);
  char store[sizeof(struct Flex) + 5 * sizeof(int)];
  struct Flex *fl = (struct Flex *)store;
  fl->n = 5;
  for (int i = 0; i < 5; i++) fl->data[i] = i * 3 + 1;
  printf("flex %d %d %zu\n", fl->n, sum(fl->data, fl->n), sizeof(struct Flex));
  struct Anon a;
  a.tag = 1;
  a.x = 10;
  a.y = 20;
  printf("anon %d %d %d\n", a.tag, a.x, a.y);
  a.tag = 2;
  a.z = 1234567890123L;
  printf("anon2 %d %ld\n", a.tag, a.z);
  int arr[10] = {[0] = 1, [4] = 5, [9] = 9};
  printf("desig %d %d %zu\n", sum(arr, 10), arr[9], _Alignof(long long));
  struct Flags cl = (struct Flags){0, 3, 4};
  printf("compound %u %u %u\n", cl.a, cl.b, cl.c);
  int *p = (int[]){1, 2, 3, 4};
  printf("clarr %d %zu\n", sum(p, 4), sizeof((int[]){1, 2, 3, 4}));
  int x = 0;
  do {
    x += 3;
    if (x == 9) continue;
    if (x > 20) break;
  } while (x < 30);
  printf("dowhile %d\n", x);
  return 0;
}
