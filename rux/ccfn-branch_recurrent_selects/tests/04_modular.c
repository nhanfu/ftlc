long f(const long *a, long n) {
  long s = 0, wraps = 0;
  for (long i = 0; i < n; i++) {
    long t = s + a[i];
    long over = t >= 1000;
    s = over ? t - 1000 : t;
    wraps += over;
  }
  return s + wraps * 10000;
}
int main(void) { long a[6] = {700, 800, 5, 999, 1, 400}; return (int)(f(a, 6) % 251); }
