double dschar(signed char c) { return (double)c; }
double duchar(unsigned char c) { return (double)c; }
double dshort(short s) { return (double)s; }
double dushort(unsigned short s) { return (double)s; }
double dint(int i) { return (double)i; }
double duint(unsigned u) { return (double)u; }
double dlong(long l) { return (double)l; }
double dulong(unsigned long l) { return (double)l; }
signed char ret_schar(int x) { return (signed char)x; }
unsigned short ret_ushort(int x) { return (unsigned short)x; }
int main(void) {
  double a = dschar(-5) + dschar(127) + duchar(250);
  double b = dshort(-1000) + dshort(32767) + dushort(65000);
  double c = dint(-400000) + duint(4000000000u);
  double d = dlong(-9000000000000L) + dulong(18000000000000000000UL);
  int x = (int)a + (int)b + (int)c + (int)d;
  return (x + (int)ret_schar(200) + (int)ret_ushort(-1)) & 255;
}
