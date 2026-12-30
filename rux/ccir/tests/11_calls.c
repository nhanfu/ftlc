void store(int *p, int v) { *p = v; }
int mix(int a, long b, char c, unsigned d) { return a + (int)b + c + (int)d; }
long many(long a, long b, long c, long d, long e, long f, long g, long h) {
  return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h;
}
int main(void) {
  int x = 0;
  store(&x, 42);
  return mix(x, 100L, 'a', 7u) + (int)many(1,2,3,4,5,6,7,8);
}
