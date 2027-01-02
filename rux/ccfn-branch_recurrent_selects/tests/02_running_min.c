long f(const long *a, long n, long *where) {
  long best = 1000000, at = 0;
  for (long i = 0; i < n; i++) {
    long v = a[i] * 3 + 1;
    if (v < best) { best = v; at = i; }
  }
  *where = at;
  return best;
}
int main(void) { long a[5] = {30, 7, 19, 2, 8}, w; return (int)(f(a, 5, &w) + w); }
