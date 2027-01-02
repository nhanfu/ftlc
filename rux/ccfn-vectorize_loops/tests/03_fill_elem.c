/* fill and elementwise loops: both lane widths, invariant operands, odd and short trips, overlapping arrays */
int printf(const char *fmt, ...);
#define N 300
static int a[N], b[N], c[N];
static long la[N], lb[N];

static __attribute__((noinline)) void fill(int *p, long n, int v) { for (long i = 0; i < n; i++) p[i] = v; }
static __attribute__((noinline)) void fill64(long *p, long n, long v) { for (long i = 0; i < n; i++) p[i] = v; }
static __attribute__((noinline)) void add(int *d, const int *x, const int *y, long n) { for (long i = 0; i < n; i++) d[i] = x[i] + y[i]; }
static __attribute__((noinline)) void scale(int *d, const int *x, long n, int k) { for (long i = 0; i < n; i++) d[i] = x[i] * k - 3; }
static __attribute__((noinline)) void mix64(long *d, const long *x, long from, long n) { for (long i = from; i < n; i++) d[i] = (x[i] ^ 85) | 2; }
static __attribute__((noinline)) void copy(int *d, const int *s, long n) { for (long i = 0; i < n; i++) d[i] = s[i]; }

static __attribute__((noinline)) long fill_to(long *p, long n) { long i; for (i = 0; i < n; i++) p[i] = -3; return i; }
static __attribute__((noinline)) void fixed64(void) { for (long i = 0; i < 67; i++) lb[i] = 12345678901L; }
static __attribute__((noinline)) void fixed32(void) { for (long i = 5; i < N; i++) c[i] = -8; }
static __attribute__((noinline)) void ufill(long *p, unsigned long from, unsigned long n) { for (unsigned long i = from; i < n; i++) p[i] = 4; }

static void reset(void) {
  for (int i = 0; i < N; i++) { a[i] = i * 31 - 500; b[i] = 1000 - i * 7; c[i] = -i; la[i] = (long)i * 100003L; lb[i] = -1; }
}
static void show(long n) {
  unsigned long h = 0, g = 0;
  for (int i = 0; i < N; i++) h = h * 1000003u + (unsigned)c[i];
  for (int i = 0; i < N; i++) g = g * 1000003u + (unsigned long)lb[i];
  printf("%ld: %lu %lu\n", n, h, g);
}

int main(void) {
  for (long n = 0; n <= 40; n++) {
    reset(); fill(c, n, 7); fill64(lb, n, -9); show(n);
    reset(); add(c, a, b, n); mix64(lb, la, 0, n); show(n);
    reset(); scale(c, a, n, 13); mix64(lb, la, 3, n); show(n);
    reset(); copy(c, a, n); add(c, c, a, n); show(n);
    reset(); copy(c + 1, c, n); show(n); /* overlap: the scalar order matters */
    reset(); add(c, c + 3, a, n); add(c + 5, c, b, n); show(n);
  }
  reset(); fill(c, N, 5); fill64(lb, N, 1); show(N);
  reset(); add(c, a, b, N); mix64(lb, la, 7, N); show(N);
  reset(); copy(c + 2, c, N - 2); show(N);
  reset(); fixed64(); fixed32(); show(N);
  for (long n = -2; n <= 21; n++) { reset(); printf("%ld ", fill_to(lb, n)); show(n); }
  reset(); ufill(lb, 3, 30); ufill(lb, 40, 40); ufill(lb, 60, 50); show(N);
  return 0;
}
