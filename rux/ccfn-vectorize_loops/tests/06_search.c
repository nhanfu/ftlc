/* search loops: every position of the hit, misses, misaligned starts, 16- and 32-bit elements, == and != */
int printf(const char *fmt, ...);
#define N 400
#define NI __attribute__((noinline))
static int a[N];
static short h[N];
static unsigned short u[N];

static NI long find(const int *p, long n, int x) { for (long i = 0; i < n; i++) if (p[i] == x) return i; return -1; }
static NI long findfrom(const int *p, long from, long n, int x) { long i; for (i = from; i < n; i++) if (p[i] == x) break; return i; }
static NI long skip(const short *p, long from, long n) { long i; for (i = from; i < n; i++) if (p[i] != 7) break; return i; }
static NI long findneg(const short *p, long n) { for (long i = 0; i < n; i++) if (p[i] == -1) return i; return -2; }
static NI long findu(const unsigned short *p, long n) { for (long i = 0; i < n; i++) if (p[i] == 65535) return i; return -3; }

int main(void) {
  for (int i = 0; i < N; i++) { a[i] = i; h[i] = 7; u[i] = i; }
  long sum = 0;
  for (long k = 0; k < 300; k += 1) {
    h[k] = -1; u[k] = 65535;
    long r1 = find(a, 300, (int)k), r2 = findfrom(a, k % 5, 300, (int)k), r3 = skip(h, k % 3, 300), r4 = findneg(h + (k & 1), 299), r5 = findu(u, 300);
    sum = sum * 31 + r1 + 3 * r2 + 5 * r3 + 7 * r4 + 11 * r5;
    if (k % 37 == 0) printf("%ld: %ld %ld %ld %ld %ld\n", k, r1, r2, r3, r4, r5);
    h[k] = 7; u[k] = k;
  }
  printf("%ld %ld %ld %ld %ld %ld\n", sum, find(a, 300, -5), find(a, 0, 0), findfrom(a, 10, 3, 1), skip(h, 0, 300), findu(u, 17));
  return 0;
}
