void f(unsigned char *p, unsigned x, int n) {
  int i;
  for (i = 0; i < n; i++) {
    p[0] = x;
    p[1] = x >> 8;
    p[2] = x >> 16;
    p[3] = x >> 24;
    p += 4;
    x = x + 1;
  }
}
int main(void) { unsigned char b[8]; f(b, 0x12345678u, 2); return b[0] + b[7]; }
