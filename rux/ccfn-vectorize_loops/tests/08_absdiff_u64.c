/* sums of absolute differences of bytes, and unsigned 64-bit min and max */
int printf(const char *fmt, ...);
#define N 300
#define NI __attribute__((noinline))
static unsigned char x[N], y[N];
static unsigned long u[N];

static NI int sad(const unsigned char *p, const unsigned char *q, long n) { int s = 3; for (long i = 0; i < n; i++) { int d = p[i] - q[i]; s += d < 0 ? -d : d; } return s; }
static NI unsigned long umax(const unsigned long *p, long n, unsigned long m) { for (long i = 0; i < n; i++) m = p[i] > m ? p[i] : m; return m; }
static NI unsigned long umin(const unsigned long *p, long n) { unsigned long m = ~0ul; for (long i = 0; i < n; i++) if (p[i] < m) m = p[i]; return m; }

int main(void) {
  for (int i = 0; i < N; i++) { x[i] = i * 31; y[i] = 255 - i * 17; u[i] = (unsigned long)(i * 7919 % 211) * 0x0123456789abcdefUL + i; }
  for (long n = 0; n <= 80; n++)
    printf("%ld: %d %d %lu %lu %lu\n", n, sad(x, y, n), sad(x + 1, y, n), umax(u, n, 5), umax(u + 3, n, 0x8000000000000000UL), umin(u, n));
  printf("%d %lu %lu\n", sad(x, y, N), umax(u, N, 0), umin(u, N));
  return 0;
}
