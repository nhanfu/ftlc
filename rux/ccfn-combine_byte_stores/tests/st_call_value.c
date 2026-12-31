unsigned g(void);
void f(unsigned char *p) {
  unsigned x = g();
  p[0] = x; p[1] = x >> 8; p[2] = x >> 16; p[3] = x >> 24;
}
unsigned g(void) { return 0x12345678u; }
int main(void) { unsigned char b[4]; f(b); return b[0] + b[3]; }
