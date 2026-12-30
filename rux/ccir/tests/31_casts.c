long f(char c, short s, int i, unsigned u, float fl, double d) {
  int a = (int)c + (int)s + i + (int)u;
  long b = (long)fl + (long)d + (long)a;
  float g = (float)i + (float)u + (float)d;
  double h = (double)i + (double)fl;
  return b + (long)g + (long)h + (long)(signed char)c + (long)(unsigned short)s;
}
int main(void) { return (int)f(-3, -1000, 123456, 4000000000u, 1.75f, -2.5); }
