void f(unsigned short *s, unsigned x) {
  s[0] = x;
  s[1] = x >> 16;
}
int main(void) { unsigned short b[2]; f(b, 0x12345678u); return b[0] + b[1]; }
