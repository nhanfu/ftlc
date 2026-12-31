int g;
int f(int c, int v, int *ip) {
  if (c) *ip = v; else *ip = g;
  signed char s = *(signed char *)ip;
  return s + *ip;
}
int main(void) { int x = 0; return f(1, 300, &x); }
