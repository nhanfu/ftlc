unsigned g;
void f(unsigned char *p, unsigned x, unsigned y) {
  p[0] = x; p[1] = x >> 8;
  g = p[1];
  p[4] = y; p[5] = y >> 8;
  g = g + p[4];
  p[8] = x >> 16; p[9] = x >> 24;
}
int main(void) { unsigned char b[10]; f(b, 0x12345678u, 0x9abcu); return b[0] + b[9] + g; }
