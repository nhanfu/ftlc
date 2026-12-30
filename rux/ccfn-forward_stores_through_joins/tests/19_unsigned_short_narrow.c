int g;
int f(int c, unsigned short *p) {
  if (c) *p = 65535; else *p = 300;
  return *p + g;
}
int main(void) { unsigned short x = 0; return f(0, &x); }
