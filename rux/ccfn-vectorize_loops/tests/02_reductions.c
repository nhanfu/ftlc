/* integer reductions: every operator, both lane widths, widened loads, odd and short trips, variable bounds */
int printf(const char *fmt, ...);
#define N 1003
static int a[N], b[N];
static long la[N];

static __attribute__((noinline)) int sum(const int *p, long n) { int s = 0; for (long i = 0; i < n; i++) s += p[i]; return s; }
static __attribute__((noinline)) int sum_from(const int *p, long from, long n, int s) { for (long i = from; i < n; i++) s += p[i]; return s; }
static __attribute__((noinline)) long sum64(const long *p, long n) { long s = 7; for (long i = 0; i < n; i++) s += p[i]; return s; }
static __attribute__((noinline)) long sum_wide(const int *p, long n) { long s = 0; for (long i = 0; i < n; i++) s += p[i]; return s; }
static __attribute__((noinline)) int dot(const int *p, const int *q, long n) { int s = 0; for (long i = 0; i < n; i++) s += p[i] * q[i]; return s; }
static __attribute__((noinline)) int xors(const int *p, long n) { int s = 5; for (long i = 0; i < n; i++) s ^= p[i] << 3; return s; }
static __attribute__((noinline)) int ors(const int *p, const int *q, long n, int k) { int s = 0; for (long i = 0; i < n; i++) s |= (p[i] & k) - q[i]; return s; }
static __attribute__((noinline)) int ands(const int *p, long n) { int s = -1; for (long i = 0; i < n; i++) s &= p[i] | 1; return s; }
static __attribute__((noinline)) long ands64(const long *p, long n, long k) { long s = -1; for (long i = 0; i < n; i++) s &= p[i] | k; return s; }
static __attribute__((noinline)) unsigned usum(const unsigned *p, unsigned long n) { unsigned s = 0; for (unsigned long i = 0; i < n; i++) s += p[i] + 3u; return s; }

int main(void) {
  for (int i = 0; i < N; i++) { a[i] = i * 7919 - 100000; b[i] = (i ^ 85) - 40; la[i] = (long)i * 2147483647L - 5; }
  for (long n = 0; n <= 40; n++)
    printf("%ld: %d %ld %ld %d %d %d %d %ld %u\n", n, sum(a, n), sum64(la, n), sum_wide(a, n), dot(a, b, n), xors(a, n),
           ors(a, b, n, 1023), ands(b, n), ands64(la, n, 6), usum((unsigned *)a, (unsigned long)n));
  printf("%d %ld %ld %d %d %d %d %ld %u\n", sum(a, N), sum64(la, N), sum_wide(a, N), dot(a, b, N), xors(a, N),
         ors(a, b, N, 77), ands(b, N), ands64(la, N, 6), usum((unsigned *)a, N));
  printf("%d %d %d %d\n", sum_from(a, 3, 100, 11), sum_from(a, 999, N, -1), sum_from(a, 50, 50, 4), sum_from(a, 60, 40, 9));
  return 0;
}
