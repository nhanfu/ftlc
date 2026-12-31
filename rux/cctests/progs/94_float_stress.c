#include <stdio.h>
#include <math.h>
#include <string.h>

union FB { float f; unsigned u; };
union DB { double d; unsigned long long u; };

static float fops(float a, float b) {
  return (a + b) * (a - b) / (b + 0.25f);
}

static double dops(double a, double b) {
  return sqrt(a * a + b * b) + fabs(a - b) * 2.0 - floor(a) + ceil(b);
}

static double loops(int n) {
  double acc = 0.0;
  float facc = 0.0f;
  for (int i = 1; i <= n; i++) {
    double x = (double)i * 0.5;
    float y = (float)i * 1.25f;
    acc += (i & 1) ? x : -x / 3.0;
    facc += y / (float)(i + 1);
  }
  return acc + (double)facc;
}

static int cmps(double a, double b) {
  int m = 0;
  m |= (a < b) << 0;
  m |= (a <= b) << 1;
  m |= (a > b) << 2;
  m |= (a >= b) << 3;
  m |= (a == b) << 4;
  m |= (a != b) << 5;
  return m;
}

int main(void) {
  float fa = 1.5f, fb = -2.25f;
  printf("fops %.6f\n", (double)fops(fa, fb));
  printf("dops %.6f\n", dops(-3.75, 2.5));
  printf("loops %.9f\n", loops(25));
  double vals[] = {0.0, -0.0, 1.0, -1.0, 3.141592653589793, 1e-300, 1e300};
  for (int i = 0; i < 7; i++)
    for (int j = 0; j < 7; j++)
      printf("%d", cmps(vals[i], vals[j]));
  printf("\n");
  double z = 0.0;
  double inf = 1.0 / z;
  double nan = z / z;
  printf("special %d %d %d %d %d\n", inf > 1.0, inf < 1.0, nan == nan, nan != nan,
         isnan(nan) != 0);
  union FB fb1, fb2, fb3;
  fb1.f = 3.14159265f;
  fb2.f = (float)3.141592653589793;
  fb3.f = fb1.f * 2.0f + 0.125f;
  printf("fbits %08x %08x %08x\n", fb1.u, fb2.u, fb3.u);
  union DB db1, db2;
  db1.d = 3.141592653589793;
  db2.d = db1.d * 0.5 + 1e-12;
  printf("dbits %016llx %016llx\n", db1.u, db2.u);
  int iv = -12345;
  unsigned uv = 3000000000U;
  long long lv = -1234567890123LL;
  unsigned long long ulv = 15000000000000000000ULL;
  printf("conv %.2f %.2f %.2f %.2f\n", (double)iv, (double)uv, (double)lv, (double)ulv);
  printf("iconv %d %u %lld %llu\n", (int)-3.75, (unsigned)3000000000.0,
         (long long)-1.0e12, (unsigned long long)9.0e18);
  printf("mix %.4f %d %.4f %d %.4f\n", 1.25, 7, -2.5f, 9, 1e-5);
  return 0;
}
