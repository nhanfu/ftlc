int f(short *p, unsigned char c) {
  short x = *p;
  x += c;
  return x;
}
int main(void) { short v = -5; return f(&v, 3); }
