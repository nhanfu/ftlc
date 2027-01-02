/* elementwise loops over 8- and 16-bit elements: wrapping, invariant operands, overlapping arrays, odd trips */
int printf(const char *fmt, ...);
#define N 300
#define NI __attribute__((noinline))
static unsigned char a[N], b[N], c[N];
static signed char s[N];
static short h[N], g[N];

static NI void add(unsigned char *d, const unsigned char *x, const unsigned char *y, long n) { for (long i = 0; i < n; i++) d[i] = x[i] + y[i]; }
static NI void key(unsigned char *d, const unsigned char *x, long n, int k) { for (long i = 0; i < n; i++) d[i] = (x[i] ^ k) - 1; }
static NI void mask(signed char *d, const signed char *x, long from, long n) { for (long i = from; i < n; i++) d[i] = (x[i] & 85) | 2; }
static NI void addh(short *d, const short *x, const short *y, long n) { for (long i = 0; i < n; i++) d[i] = x[i] - y[i] + 300; }
static NI void fixed(unsigned char *d, const unsigned char *x) { for (long i = 0; i < 97; i++) d[i] = x[i] + 200; }

static void reset(void) {
  for (int i = 0; i < N; i++) { a[i] = i * 31; b[i] = 255 - i * 7; c[i] = i; s[i] = i * 59; h[i] = i * 3001; g[i] = -i * 5; }
}
static void show(long n) {
  unsigned long x = 0, y = 0, z = 0;
  for (int i = 0; i < N; i++) { x = x * 1000003u + c[i]; y = y * 1000003u + (unsigned char)s[i]; z = z * 1000003u + (unsigned short)h[i]; }
  printf("%ld: %lu %lu %lu\n", n, x, y, z);
}

int main(void) {
  for (long n = 0; n <= 100; n++) {
    reset(); add(c, a, b, n); addh(h, h, g, n); mask(s, s, 0, n); show(n);
    reset(); key(c, a, n, 0x1234); mask(s, s, 3, n); addh(h, g, g, n); show(n);
    reset(); add(c + 1, c, a, n); key(c, c + 2, n, 7); mask(s + 5, s, 0, n); addh(h + 1, h, g, n); show(n);
  }
  reset(); fixed(c, a); show(97);
  reset(); add(c, a, b, N); addh(h, h, g, N); show(N);
  return 0;
}
