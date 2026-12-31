int g;
int f(int c, int *ip) {
  if (c) *ip = 0x80000001; else *ip = 0x7f;
  unsigned int u = *(unsigned int *)ip;
  int s = *ip;
  return (int)(u >> 1) + s + g;
}
int main(void) { int x = 0; return f(0, &x); }
