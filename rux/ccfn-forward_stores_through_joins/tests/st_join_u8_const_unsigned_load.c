int g;
int f(int c, int *p) {
  if (c) *p = 255; else *p = g;
  unsigned char b = *(unsigned char *)p;
  return b + *p;
}
int main(void) { int x = 0; return f(1, &x); }
