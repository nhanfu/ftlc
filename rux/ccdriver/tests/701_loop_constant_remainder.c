/* a loop value that starts at the divisor is not constant: the remainder by 7 is a high multiply, which the loop
   constant propagation must evaluate, not take as zero */
int printf(const char *, ...);
static unsigned long f(unsigned long v, long m) {
  unsigned long a = v;
  long s = m;
  for (short i = 2; i >= 0; i--) {
    for (signed char j = 0; j < 2; j++) {
    }
    a = a % 7;
    s = s * 3 + (long)a;
  }
  return a + (unsigned long)s * 10;
}
static long g(long v) {
  long a = v;
  for (int i = 0; i < 3; i++) a = a / 7;
  return a;
}
int main(void) {
  printf("%lu %lu %ld %ld\n", f(7, 0), f(6, 1), g(7), g(-2401));
  return 0;
}
