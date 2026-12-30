void f(unsigned char *p, unsigned x) {
  p[0] = (unsigned char)(x & 255);
  p[1] = (unsigned char)((x >> 8) & 255);
  p[2] = (unsigned char)((x >> 16) & 255);
  p[3] = (unsigned char)((x >> 24) & 255);
}
int main(void) { unsigned char b[4]; f(b, 0x12345678u); return b[0] + b[3]; }
