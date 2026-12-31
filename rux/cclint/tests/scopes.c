int h(int x) {
  int y = x;
  {
    int y = 2;
    x += y;
  }
  int z;
  z = 1;
  int w = 0, *pw = &w, **ppw = &pw;
  char *s = "a//b /* not a comment */";
  char q = '"';
  const char *const names = 0;
  double d = 1.5;
  unsigned char uc = 'x';
  return x;
}
void v(int n) {
  if (n) return;
  while (n) { n--; continue; n++; }
  return;
  ;
  n = 0;
}
int w2(void) {
  return 1;
  {
    return 2;
  }
}
int w3(int a) {
  if (a) {
    return 1;
  } else {
    return 2;
  }
  return 3;
}
int w4(int a) { switch (a) { default: return 1; } }
int w5(int a) { while (a) return 1; }
int w6(int a) { label: if (a) goto label; }
