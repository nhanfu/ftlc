int printf(const char *fmt, ...);
unsigned long bigu(void) {
  unsigned long u = 1000000000ul;
  u = u * 1000000000ul * 10ul;
  return u;
}
int main(void) {
  unsigned long u = bigu();
  double d = (double)u;
  unsigned long back = (unsigned long)d;
  unsigned long diff = back - u;
  printf("%.1f %lu %lu\n", d, back, diff);
  return (int)(diff & 127);
}
