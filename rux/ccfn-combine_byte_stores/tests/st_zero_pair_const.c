void f(unsigned char *p) {
  unsigned x = 0;
  p[0] = x; p[1] = x >> 8;
  p[2] = 0; p[3] = 1;
}
int main(void) { unsigned char b[4]; f(b); return b[0] + b[3]; }
