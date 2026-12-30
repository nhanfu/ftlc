double f(unsigned u, long l, unsigned long ul, char c, unsigned char uc, short s, unsigned short us) {
  double a = u;
  double b = l;
  double d = ul;
  double e = c;
  double g = uc;
  double h = s;
  double i = us;
  float af = (float)u;
  float bf = (float)l;
  float df = (float)ul;
  unsigned uu = (unsigned)a;
  unsigned long uul = (unsigned long)b;
  unsigned char uuc = (unsigned char)a;
  short ss = (short)a;
  return a + b + d + e + g + h + i + (double)af + (double)bf + (double)df + uu + (double)uul + uuc + ss;
}

int main(void) {
  return (int)f(7u, -9, 11ul, 2, 250, -3, 65000);
}
