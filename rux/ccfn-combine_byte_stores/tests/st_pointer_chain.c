void f(unsigned char *p, unsigned x) {
  unsigned char *a = p + 1;
  unsigned char *c = a + 1;
  p[0] = x;
  a[0] = x >> 8;
  c[0] = x >> 16;
  p[3] = x >> 24;
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[3]; }
