int f(int c, unsigned char *cp, int *ip) {
  if (c) *cp = 0xf0; else *cp = 0x0f;
  int v = *ip;
  unsigned char b = *cp;
  return v + b;
}
int main(void) { int x = 0; return f(1, (unsigned char *)&x, &x); }
