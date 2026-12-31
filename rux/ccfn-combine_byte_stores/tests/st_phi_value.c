void f(unsigned char *p, int c) {
  unsigned x = c ? 0x1234u : 0x5678u;
  p[0] = x; p[1] = x >> 8;
}
int main(void) { unsigned char b[2]; f(b, 1); return b[0] + b[1]; }
