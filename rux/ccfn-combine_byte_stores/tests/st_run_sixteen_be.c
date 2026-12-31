void f(unsigned char *p, unsigned x) {
  int i;
  for (i = 0; i < 16; i++) p[15 - i] = x;
  p[0] = x >> 24;
  p[1] = x >> 16;
}
int main(void) { unsigned char b[16]; f(b, 0x12345678u); return b[0] + b[15]; }
