long f(unsigned long x) {
  unsigned long c = x & 31; long r, s;
  if (c < 4) { r = 1L << 40; s = 7; goto out; }
  if (c < 9) { r = (long)c * -1000000007L; s = 7; goto out; }
  if (c == 20) { r = 5; s = 7; goto out; }
  if (c >= 28) { r = (long)(c >> 1) - 30; s = 7; goto out; }
  r = -2; s = 7;
out:
  return r + s;
}
int main(void) { return (int)(f(29) & 255); }
