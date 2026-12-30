int g;
int f(int c, unsigned char *p) {
  if (c) *p = 200; else *p = 17;
  return *p + g;
}
int main(void) { unsigned char x = 0; return f(0, &x); }
