int g;
int f(int c, int *ip) {
  if (c) *ip = 0x1ff; else *ip = 0x80;
  unsigned char b = *(unsigned char *)ip;
  signed char s = *(signed char *)ip;
  return b + s + g;
}
int main(void) { int x = 0; return f(1, &x); }
