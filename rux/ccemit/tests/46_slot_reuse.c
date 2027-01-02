/* Values whose live ranges do not overlap share a stack slot. deep() has a few
   hundred values and recurses 5000 deep: with a slot per value it overflows the
   stack. The rest reads values far from where they are made: across branches,
   loops, a folded address, a logical operator and a longjmp. */
#include <stdio.h>
#include <setjmp.h>

static int v[64];

static void show(long n) {
  char s[24];
  int i = 23;
  int neg = n < 0;
  if (neg)
    n = -n;
  s[i] = 0;
  do {
    s[--i] = '0' + n % 10;
    n /= 10;
  } while (n);
  if (neg)
    s[--i] = '-';
  puts(s + i);
}

#define CASE(n)                                                               \
  case n:                                                                     \
    r = (x * (n + 3) + (x >> 2) - n) ^ (x * 7 + n * n);                       \
    r += v[(x + n) & 63] * (r & 15) - (r / (n + 1)) + (x % (n + 2));          \
    r ^= (r << 3) + (r >> 5) + x * n + (x ^ n) * 11;                          \
    break;
#define CASES(n) CASE(n) CASE(n + 1) CASE(n + 2) CASE(n + 3) CASE(n + 4)      \
  CASE(n + 5) CASE(n + 6) CASE(n + 7) CASE(n + 8) CASE(n + 9)

static int deep(int x, int depth) {
  int r = 0;
  switch (x % 100) {
    CASES(0) CASES(10) CASES(20) CASES(30) CASES(40)
    CASES(50) CASES(60) CASES(70) CASES(80) CASES(90)
  default:
    r = 1;
  }
  if (depth == 0)
    return r;
  return (deep((x + 17) & 1023, depth - 1) * 31 + r) & 0xffffff;
}

static int far_use(int a, int b) {
  int early = a * 13 + b;
  int small = a < b;
  int sum = 0;
  for (int i = 0; i < 40; i++) {
    int t = (i * a + b) & 63;
    if (v[t] > 10 && (i & 1 || v[(t + 1) & 63] < 40))
      sum += v[t] * 3 + t;
    else
      sum -= small ? t : -t;
  }
  return sum * 7 + early + (small && early > 3 ? sum : early);
}

static jmp_buf jb;

static void jump(int n) {
  int a = n * 3, b = n + 4, c = a * b - n;
  if (c > 0)
    longjmp(jb, c);
}

static int jumps(int n) {
  int keep = n * 101 + 7;
  int got = setjmp(jb);
  if (got == 0) {
    jump(n);
    return -1;
  }
  return got + keep;
}

int main(void) {
  for (int i = 0; i < 64; i++)
    v[i] = (i * 37 + 11) % 53;
  show(deep(5, 5000));
  show(far_use(3, 9));
  show(far_use(11, 2));
  show(jumps(6));
  return far_use(7, 7) & 127;
}
