/* converting element-wise loops: 64-bit multiply, unsigned compares, widening and narrowing stores, odd and short
 * trips, overlapping and in-place arrays */
int printf(const char *fmt, ...);
#define N 200
#define NI __attribute__((noinline))
static long la[N], lb[N], lc[N];
static int a[N], b[N], c[N];
static unsigned char x[N], y[4 * N];
static signed char sc[N];
static short h[N], g[N];
static unsigned short uh[N];

static NI void mul64(long *d, const long *p, const long *q, long n) { for (long i = 0; i < n; i++) d[i] = p[i] * q[i]; }
static NI void mulk(long *d, const long *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] * 100003; }
static NI void mulw(long *d, const long *p, long n, long k) { for (long i = 0; i < n; i++) d[i] = (p[i] * k) + p[i] * -7; }
static NI void smul(long *d, const int *p, const int *q, long n) { for (long i = 0; i < n; i++) d[i] = (long)p[i] * q[i]; }
static NI void umul(long *d, const unsigned *p, long n) { for (long i = 0; i < n; i++) d[i] = (long)p[i] * 3 + 1; }
static NI void lt(int *d, const unsigned *p, const unsigned *q, long n) { for (long i = 0; i < n; i++) d[i] = p[i] < q[i]; }
static NI void le(int *d, const unsigned *p, const unsigned *q, long n) { for (long i = 0; i < n; i++) d[i] = p[i] <= q[i]; }
static NI void gt(int *d, const unsigned *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] > 100u; }
static NI void ge(int *d, const unsigned *p, long n, unsigned k) { for (long i = 0; i < n; i++) d[i] = p[i] >= k; }
static NI void widen(int *d, const unsigned char *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] + 1; }
static NI void widens(int *d, const short *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] * 3; }
static NI void widensc(int *d, const signed char *p, long n) { for (long i = 0; i < n; i++) d[i] = (p[i] >> 1) - 5; }
static NI void widenu(int *d, const unsigned short *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] ^ 7; }
static NI void widenl(long *d, const int *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i]; }
static NI void widenul(long *d, const unsigned *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i]; }
static NI void narrow(unsigned char *d, const int *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i]; }
static NI void narrows(short *d, const int *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] + 7; }
static NI void half(unsigned char *d, const unsigned short *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] >> 3; }
static NI void twice(short *d, const unsigned char *p, long n) { for (long i = 0; i < n; i++) d[i] = p[i] * 2; }

static void reset(void) {
  for (int i = 0; i < N; i++) {
    la[i] = (long)(i - 50) * 0x123456789abL; lb[i] = (long)(i * 7919) * -0x100000001L + 3; lc[i] = 0;
    a[i] = (i * 7919 % 401) - 200 + (i % 17 == 0 ? 2000000000 : 0); b[i] = (i * 31 % 257) - 128; c[i] = -1;
    x[i] = i * 37; sc[i] = i * 59; h[i] = i * 3001; g[i] = 0; uh[i] = i * 4001;
  }
  for (int i = 0; i < 4 * N; i++) y[i] = i;
}
static unsigned long mix(unsigned long h0, const void *p, int bytes) {
  const unsigned char *q = p;
  for (int i = 0; i < bytes; i++) h0 = h0 * 1000003u + q[i];
  return h0;
}
static void show(long n) {
  unsigned long r = mix(1, lc, sizeof lc);
  r = mix(r, c, sizeof c); r = mix(r, y, sizeof y); r = mix(r, g, sizeof g);
  printf("%ld: %lu\n", n, r);
}

int main(void) {
  for (long n = 0; n <= 40; n++) {
    reset(); mul64(lc, la, lb, n); show(n); mulk(lc, la, n); show(n); mulw(lc, lb, n, -123456789012L); show(n);
    smul(lc, a, b, n); show(n); umul(lc, (unsigned *)a, n); show(n);
    lt(c, (unsigned *)a, (unsigned *)b, n); show(n); le(c, (unsigned *)b, (unsigned *)a, n); show(n);
    gt(c, (unsigned *)a, n); show(n); ge(c, (unsigned *)b, n, 5u); show(n);
    widen(c, x, n); show(n); widens(c, h, n); show(n); widensc(c, sc, n); show(n); widenu(c, uh, n); show(n);
    widenl(lc, a, n); show(n); widenul(lc, (unsigned *)a, n); show(n);
    narrow(y, a, n); show(n); narrows(g, a, n); show(n); half(y + 5, uh, n); show(n); twice(g, x, n); show(n);
    /* the same array in and out, and stores that overlap what is still to be read */
    mul64(la, la, la, n); mul64(la + 1, la, lb, n); show(mix(2, la, sizeof la) % 100000);
    lt((int *)a, (unsigned *)a, (unsigned *)b, n); gt(a + 1, (unsigned *)a, n); show(mix(3, a, sizeof a) % 100000);
    widen((int *)y, y, n); show(n); narrow(y + 2, (int *)y, n); show(n); narrow((unsigned char *)b, b, n); widen(b, (unsigned char *)b, n); show(mix(4, b, sizeof b) % 100000);
  }
  reset(); mul64(lc, la, lb, N); widen(c, x, N); narrow(y, a, N); show(N);
  return 0;
}
