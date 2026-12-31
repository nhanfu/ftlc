void f(unsigned char *p, unsigned char *q, unsigned x) {
  p[0] = x;
  q[0] = x >> 16;
  p[1] = x >> 8;
  p[2] = x >> 16;
}
int main(void) { unsigned char a[4], b[4]; f(a, b, 0x12345678u); return a[0] + a[2] + b[0]; }
