/* `for (int i ...)` loops: the counter is widened to 64 bits and the loop vectorized */
int printf(const char *fmt, ...);
#define N 300
#define NI __attribute__((noinline))
static int a[N], b[N], c[N];
static unsigned char x[N];

static NI int sum(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static NI int sumfrom(const int *p, int from, int n) { int s = 0; for (int i = from; i < n; i++) s += p[i]; return s; }
static NI void add(int *d, const int *p, const int *q, int n) { for (int i = 0; i < n; i++) d[i] = p[i] + q[i]; }
static NI void fill(unsigned char *d, int n) { for (int i = 0; i < n; i++) d[i] = 3; }
static NI int cnt(const unsigned char *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i] == 9; return s; }
static NI int last(const int *p, int n) { int i, s = 0; for (i = 0; i < n; i++) s ^= p[i]; return s + i; }
static NI int fixed(void) { int s = 0; for (int i = 0; i < 137; i++) s += a[i]; return s; }

int main(void) {
  for (int i = 0; i < N; i++) { a[i] = i * 31 - 500; b[i] = 1000 - i * 7; x[i] = i % 11; }
  for (int n = -2; n <= 60; n++) {
    add(c, a, b, n);
    printf("%d: %d %d %d %d %d %d\n", n, sum(a, n), sumfrom(a, 5, n), sum(c, n > 0 ? n : 0), cnt(x, n), last(b, n), sumfrom(a + 100, -n, 0));
    fill(x + 100, n); printf("%d %d\n", cnt(x + 100, n > 0 ? n : 0), x[100 + (n > 0 ? n : 0)]);
  }
  printf("%d %d %d\n", fixed(), sum(a, N), cnt(x, N));
  return 0;
}
