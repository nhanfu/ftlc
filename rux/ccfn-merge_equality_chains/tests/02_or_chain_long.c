volatile long sink;
long h(long x) {
  long r = 0;
  if (x == 0 || x == 8 || x == 9) r = 2;
  return r + x;
}
long k(long x) {
  if (x == -3 || x == -1 || x == 2 || x == 5) sink = x;
  return x * 2;
}
int main(void) { return (int)(h(9) + k(2)); }
