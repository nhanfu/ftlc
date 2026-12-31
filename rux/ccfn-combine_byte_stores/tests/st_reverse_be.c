void f(unsigned char *p, unsigned x) {
  p[1] = x;
  p[0] = x >> 8;
}
int main(void) { unsigned char b[2]; f(b, 0x1234u); return b[0] + b[1]; }
