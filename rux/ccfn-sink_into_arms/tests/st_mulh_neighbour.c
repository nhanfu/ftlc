long g, h;
unsigned long m;
int f(long x, long c) {
  long t = x * 1234567;
  unsigned long hi = ((unsigned long)x * 98765ul) >> 32;
  m = hi;
  if (c) g = t;
  else h = 4;
  return (int)(g + h + (long)m);
}
int main(void) { return f(3, 1); }
