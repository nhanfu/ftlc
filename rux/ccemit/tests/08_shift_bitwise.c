int main(void) {
  int a = 12345;
  int na = -12345;
  unsigned int u = 3456789012u;
  long l = 9876543210123L;
  long nl = -9876543210123L;
  unsigned long ul = 15000000000000000000ULL;
  int r = 0;
  r += (a << 3) ^ (a >> 2);
  r += (na >> 2);
  r += (a & 255) + (a | 16) + (a ^ 3) + (~a);
  r += (int)(u >> 5) + (int)(u << 2);
  r += (int)(l >> 7) + (int)(l << 1);
  r += (int)(nl >> 7) + (int)(nl << 1);
  r += (int)(ul >> 9) + (int)(ul << 3);
  r += (-a) + (int)(-l) + (int)(-nl);
  return r & 255;
}
