void f(unsigned char *p, unsigned x) {
  p[0] = x;
  p[0] = x >> 8;
  p[1] = x >> 16;
}
int main(void) { unsigned char b[2]; f(b, 0x12345678u); return b[0] + b[1]; }
