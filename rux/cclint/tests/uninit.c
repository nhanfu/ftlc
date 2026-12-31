struct s { int a; };
int use(int v);

int u1(void) {
  int x;
  return x;
}
int u2(void) {
  int *p;
  int y = *p;
  return y;
}
int u3(int c) {
  int x;
  if (c) x = 1;
  return x;
}
int u4(void) {
  int a, b;
  a = b + 1;
  return a;
}
int u5(void) {
  int x;
  x = 1;
  return x;
}
int u6(void) {
  unsigned long n;
  use(1);
  n += 2;
  return (int)n;
}
int u7(void) {
  int k;
  (void)k;
  return use(k);
}
int u8(void) {
  char c;
  { use(c); }
  return 0;
}
int u9(void) {
  struct s *q;
  return q->a;
}
int u10(void) {
  int z;
  use(sizeof z);
  int *pz = &z;
  return *pz;
}
union u { int i; char c; };
int u11(void) {
  union u *p;
  return p->i;
}
int u12(void) {
  const char *s;
  return *s;
}
