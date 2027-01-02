/* min/max, count and byte-sum reductions: signed and unsigned, narrow elements, odd and short trips */
int printf(const char *fmt, ...);
#define N 1003
#define NI __attribute__((noinline))
static int a[N];
static long la[N];
static unsigned char b[N];
static signed char sc[N];
static short h[N];

static NI int maxi(const int *p, long n) { int m = -2147483647 - 1; for (long i = 0; i < n; i++) if (p[i] > m) m = p[i]; return m; }
static NI int mini(const int *p, long n, int m) { for (long i = 0; i < n; i++) m = p[i] < m ? p[i] : m; return m; }
static NI unsigned maxu(const unsigned *p, long n) { unsigned m = 0; for (long i = 0; i < n; i++) m = m < p[i] ? p[i] : m; return m; }
static NI unsigned minu(const unsigned *p, long n) { unsigned m = ~0u; for (long i = 0; i < n; i++) m = p[i] <= m ? p[i] : m; return m; }
static NI long maxl(const long *p, long n, long m) { for (long i = 0; i < n; i++) m = p[i] >= m ? p[i] : m; return m; }
static NI long minl(const long *p, long n) { long m = 123456789012345L; for (long i = 0; i < n; i++) if (p[i] < m) m = p[i]; return m; }
static NI int eq(const int *p, long n, int x) { int c = 0; for (long i = 0; i < n; i++) c += p[i] == x; return c; }
static NI int ne(const int *p, long n) { int c = 100; for (long i = 0; i < n; i++) c += p[i] != 3; return c; }
static NI int lt0(const int *p, long n) { int c = 0; for (long i = 0; i < n; i++) if (p[i] < 0) c++; return c; }
static NI int ge(const int *p, long n, int x) { int c = 0; for (long i = 0; i < n; i++) c += p[i] >= x; return c; }
static NI int le(const int *p, long n, int x) { int c = 0; for (long i = 0; i < n; i++) c += (p[i] & 127) <= x; return c; }
static NI int ugt(const unsigned *p, long n, unsigned x) { int c = 0; for (long i = 0; i < n; i++) c += p[i] > x; return c; }
static NI int ult(const unsigned *p, long n) { int c = 0; for (long i = 0; i < n; i++) c += p[i] < 0x80000003u; return c; }
static NI long cntl(const long *p, long n, long x) { long c = 0; for (long i = 0; i < n; i++) c += p[i] > x; return c; }
static NI long cntw(const int *p, long n, int x) { long c = 5; for (long i = 0; i < n; i++) c += p[i] == x; return c; }
static NI long cntc(const char *p, long n, char x) { long c = 0; for (long i = 0; i < n; i++) c += p[i] == x; return c; }
static NI int cntb(const unsigned char *p, long n) { int c = 0; for (long i = 0; i < n; i++) c += p[i] > 100; return c; }
static NI int bsum(const unsigned char *p, long n) { int s = 7; for (long i = 0; i < n; i++) s += p[i]; return s; }
static NI long bsuml(const unsigned char *p, long n) { long s = 0; for (long i = 0; i < n; i++) s += p[i]; return s; }
static NI int ssum(const signed char *p, long n) { int s = 0; for (long i = 0; i < n; i++) s += p[i]; return s; }
static NI int hsum(const short *p, long n) { int s = 0; for (long i = 0; i < n; i++) s += p[i] * p[i]; return s; }
static NI int hmax(const unsigned short *p, long n) { int m = 0; for (long i = 0; i < n; i++) if (p[i] > m) m = p[i]; return m; }
static NI long usum64(const unsigned *p, long n) { long s = 0; for (long i = 0; i < n; i++) s += p[i]; return s; }

int main(void) {
  for (int i = 0; i < N; i++) {
    a[i] = (i * 7919 % 2003) - 1001 + (i % 97 == 0 ? 2000000000 : 0) - (i % 89 == 0 ? 2000000000 : 0);
    la[i] = (long)a[i] * 100003L - 17;
    b[i] = i * 37 + i / 7;
    sc[i] = i * 59 - 7;
    h[i] = i * 3001 - 900;
  }
  for (long k = 0; k <= 70; k++) {
    long n = k < 66 ? k : k == 66 ? 127 : k == 67 ? 128 : k == 68 ? 255 : k == 69 ? 1000 : N;
    printf("%ld: %d %d %u %u %ld %ld", n, maxi(a, n), mini(a, n, 40), maxu((unsigned *)a, n), minu((unsigned *)a, n), maxl(la, n, -5), minl(la, n));
    printf(" | %d %d %d %d %d %d %d", eq(a, n, a[5]), ne(a, n), lt0(a, n), ge(a, n, -3), le(a, n, 64), ugt((unsigned *)a, n, 1000u), ult((unsigned *)a, n));
    printf(" | %ld %ld %ld %d", cntl(la, n, 0), cntw(a, n, a[3]), cntc((char *)b, n, (char)b[2]), cntb(b, n));
    printf(" | %d %ld %d %d %d %ld\n", bsum(b, n), bsuml(b, n), ssum(sc, n), hsum(h, n), hmax((unsigned short *)h, n), usum64((unsigned *)a, n));
  }
  return 0;
}
