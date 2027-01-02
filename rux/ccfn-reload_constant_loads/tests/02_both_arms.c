static long scale[4] = {10, 20, 30, 40};
long f(long i, long x) {
  long s = scale[i & 3];
  if (x & 1) x = s * x;
  else x = x - s;
  return x + 1;
}
int main(void) { return (int)(f(1, 3) + f(2, 4)) & 255; }
