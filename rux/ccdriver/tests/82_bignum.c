#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE 1000000000U
#define MAXD 32

typedef struct {
  unsigned int d[MAXD];
  int n;
  int neg;
} Big;

static void big_zero(Big *a) {
  memset(a, 0, sizeof *a);
}

static void big_set(Big *a, unsigned long long v) {
  big_zero(a);
  while (v) {
    a->d[a->n++] = (unsigned int)(v % BASE);
    v /= BASE;
  }
}

static void big_trim(Big *a) {
  while (a->n > 0 && a->d[a->n - 1] == 0) a->n--;
  if (a->n == 0) a->neg = 0;
}

static int big_cmp_abs(const Big *a, const Big *b) {
  if (a->n != b->n) return a->n < b->n ? -1 : 1;
  for (int i = a->n - 1; i >= 0; i--) {
    if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
  }
  return 0;
}

static void big_add_abs(Big *r, const Big *a, const Big *b) {
  big_zero(r);
  int n = a->n > b->n ? a->n : b->n;
  unsigned long long carry = 0;
  for (int i = 0; i < n; i++) {
    unsigned long long s = carry;
    if (i < a->n) s += a->d[i];
    if (i < b->n) s += b->d[i];
    r->d[i] = (unsigned int)(s % BASE);
    carry = s / BASE;
  }
  r->n = n;
  if (carry) r->d[r->n++] = (unsigned int)carry;
}

static void big_sub_abs(Big *r, const Big *a, const Big *b) {
  big_zero(r);
  long long borrow = 0;
  for (int i = 0; i < a->n; i++) {
    long long x = (long long)a->d[i] - borrow - (i < b->n ? (long long)b->d[i] : 0);
    if (x < 0) { x += BASE; borrow = 1; } else borrow = 0;
    r->d[i] = (unsigned int)x;
  }
  r->n = a->n;
  big_trim(r);
}

static void big_add(Big *r, const Big *a, const Big *b) {
  if (a->neg == b->neg) {
    big_add_abs(r, a, b);
    r->neg = a->neg;
  } else if (big_cmp_abs(a, b) >= 0) {
    big_sub_abs(r, a, b);
    r->neg = a->neg;
  } else {
    big_sub_abs(r, b, a);
    r->neg = b->neg;
  }
  big_trim(r);
}

static void big_mul(Big *r, const Big *a, const Big *b) {
  Big t;
  big_zero(&t);
  t.n = a->n + b->n;
  for (int i = 0; i < a->n; i++) {
    unsigned long long carry = 0;
    for (int j = 0; j < b->n; j++) {
      unsigned long long cur = t.d[i + j] + (unsigned long long)a->d[i] * b->d[j] + carry;
      t.d[i + j] = (unsigned int)(cur % BASE);
      carry = cur / BASE;
    }
    int k = i + b->n;
    while (carry) {
      unsigned long long cur = t.d[k] + carry;
      t.d[k] = (unsigned int)(cur % BASE);
      carry = cur / BASE;
      k++;
    }
  }
  t.neg = (a->neg != b->neg);
  big_trim(&t);
  *r = t;
}

static void big_from_dec(Big *a, const char *s) {
  int neg = 0;
  if (*s == '-') { neg = 1; s++; }
  Big ten, cur;
  big_set(&ten, 10);
  big_zero(&cur);
  for (; *s; s++) {
    if (*s < '0' || *s > '9') continue;
    big_mul(&cur, &cur, &ten);
    Big dig;
    big_set(&dig, (unsigned long long)(*s - '0'));
    big_add(&cur, &cur, &dig);
  }
  cur.neg = neg && cur.n > 0;
  *a = cur;
}

static void big_print(const Big *a) {
  if (a->neg) putchar('-');
  if (a->n == 0) { putchar('0'); return; }
  printf("%u", a->d[a->n - 1]);
  for (int i = a->n - 2; i >= 0; i--) printf("%09u", a->d[i]);
}

static unsigned int big_mod_small(const Big *a, unsigned int m) {
  unsigned long long r = 0;
  for (int i = a->n - 1; i >= 0; i--) r = (r * BASE + a->d[i]) % m;
  return (unsigned int)r;
}

int main(void) {
  Big a, b, c, p;
  big_from_dec(&a, "123456789012345678901234567890");
  big_from_dec(&b, "987654321098765432109876543210");
  big_add(&c, &a, &b);
  big_print(&c); putchar('\n');
  big_mul(&p, &a, &b);
  big_print(&p); putchar('\n');
  printf("mod=%u %u %d\n", big_mod_small(&p, 97), big_mod_small(&p, 1000003), big_cmp_abs(&a, &b));
  Big one;
  big_set(&one, 1);
  Big f;
  big_set(&f, 1);
  for (int i = 1; i <= 100; i++) {
    Big t;
    big_set(&t, (unsigned long long)i);
    big_mul(&f, &f, &t);
  }
  big_print(&f); putchar('\n');
  big_from_dec(&b, "-999999999999999999999");
  big_add(&c, &a, &b);
  big_print(&c); putchar('\n');
  return 0;
}
