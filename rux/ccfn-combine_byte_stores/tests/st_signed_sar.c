void f(unsigned char *p, int x) {
  p[0] = x;
  p[1] = x >> 8;
  p[2] = x >> 16;
  p[3] = x >> 24;
}
int main(void) { unsigned char b[4]; f(b, -2); return b[0] + b[3]; }
