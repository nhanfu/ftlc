int printf(const char *fmt, ...);
#define N 131
float a[N], b[N], c[N], r[N];
double x[N], y[N], z[N], w[N];
int ia[N], ir[N];
__attribute__((noinline)) void init(void) {
  for (int i = 0; i < N; i++) {
    a[i] = (float)(i * 37 % 101) / 7 - 5; b[i] = (float)(i * 53 % 97) / 11 + 1; c[i] = (float)(i % 13) - 6;
    x[i] = (double)(i * 71 % 113) / 9 - 4; y[i] = (double)(i * 29 % 89) / 5 + 2; z[i] = (double)(i % 17) - 8;
    ia[i] = i * 1009 - 60000;
  }
}
static void sumf(const float *p) { double s = 0; for (int i = 0; i < N; i++) s = s * 0.5 + p[i]; printf("%.6f\n", s); }
static void sumd(const double *p) { double s = 0; for (int i = 0; i < N; i++) s = s * 0.5 + p[i]; printf("%.9f\n", s); }
#define F(e) do { for (int i = 0; i < N; i++) r[i] = (e); sumf(r); } while (0)
#define D(e) do { for (int i = 0; i < N; i++) w[i] = (e); sumd(w); } while (0)
__attribute__((noinline)) void floats(void) {
  F(a[i] + b[i]); F(a[i] - b[i]); F(a[i] * b[i]); F(a[i] / b[i]); F(a[i] * b[i] + c[i]); F(a[i] < b[i] ? a[i] : b[i]);
  F(a[i] > b[i] ? a[i] : b[i]); F(-a[i]); F(__builtin_fabsf(a[i])); F(__builtin_sqrtf(b[i])); F((float)ia[i]);
  F(a[i] * 2.5f + 1.0f); F(a[i] > 0 ? b[i] : c[i]);
  for (int i = 0; i < N; i++) ir[i] = (int)(a[i] * 100);
  { long long s = 0; for (int i = 0; i < N; i++) s = s * 31 + ir[i]; printf("%lld\n", s); }
}
__attribute__((noinline)) void doubles(void) {
  D(x[i] + y[i]); D(x[i] - y[i]); D(x[i] * y[i]); D(x[i] / y[i]); D(x[i] * y[i] + z[i]); D(x[i] < y[i] ? x[i] : y[i]);
  D(x[i] > y[i] ? x[i] : y[i]); D(-x[i]); D(__builtin_fabs(x[i])); D(__builtin_sqrt(y[i])); D((double)ia[i]);
  D(x[i] > 0 ? y[i] : z[i]);
  { double s = 0; for (int i = 0; i < N; i++) s += x[i] * y[i]; printf("%.9f\n", s); }
}
int main(void) { init(); floats(); doubles(); return 0; }
