int g;
int f(int c, int *ip) {
  if (c) *ip = -1; else *ip = -129;
  signed char s = *(signed char *)ip;
  unsigned char u = *(unsigned char *)ip;
  return s + u + g;
}
int main(void) { int x = 0; return f(0, &x); }
