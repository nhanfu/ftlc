long f(int c, long a) {
  long r;
  if (c) r = 0x123456789L; else r = a;
  long s = c ? 0x7fffffffffLL : a + 1;
  return r + s;
}
int main(void) { return (int)f(1, 2); }
