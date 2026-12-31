volatile long sink;
long f(long x, long y) {
  long r = y;
  if (x == 100 || x == 101 || x == 103) r = y * 2;
  return r + x;
}
int main(void) { return (int)f(101, 4); }
