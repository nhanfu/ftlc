struct s { int a[4]; int b; int tail[1]; };
union u { int a[2]; int b[3]; };
int g[10];
char str[] = "hi";
int sq[] = {1, 2, 3};
const int N = 10;
void use(int);
int f(struct s *p, struct s v, int k, int *q) {
  int a[10];
  int m[3][4];
  a[10] = 1;
  a[-1] = 1;
  g[11] = 2;
  str[5] = 0;
  sq[3] = 0;
  a[N] = 0;
  int *e = &a[10];
  int *e2 = &a[11];
  use(a[10] & a[12]);
  p->a[4] = 1;
  v.a[5] = 1;
  p->tail[5] = 1;
  m[3][0] = 1;
  m[1][4] = 1;
  use(sizeof(a[20]));
  if (0) a[20] = 1;
  if (1) k = 1; else a[20] = 1;
  while (0) a[20] = 1;
  k = 0 ? a[21] : a[22];
  k = k && a[23];
  k = 0 && a[24];
  q[20] = 1;
  e = &k + a[25];
  e = (e) ? &a[10] : 0;
  return a[1u - 2u] + a[3 + 9];
}
void loops(void) {
  int a[5];
  for (int i = 0; i <= 5; i++) a[i] = 0;
  for (int i = 0; i < 6; ++i) { use(a[i]); }
  int j;
  for (j = 0; j <= 5; j++) a[j] = 0;
  for (int i = 0; i <= 5; i++) { if (i < 5) a[i] = 0; }
  for (int i = 0; i <= 5; i++) { a[i] = 0; break; }
  for (int i = 0; i <= 5; i++) { a[i] = 0; i++; }
  for (int i = 0; i <= 5; i += 2) a[i] = 0;
  for (int i = 0; i < 9; i++) { use(i); a[i] = i; }
  for (int i = 7; i < 9; i++) a[i] = i;
  for (int i = 3; i < 3; i++) a[i] = i;
  for (int i = 0; i < 9; i++) { a[0] = i ? a[i] : 1; }
  for (int i = 0; i < 9; i++) { for (int k = 0; k < 2; k++) a[i] = 1; }
  for (int i = 0; i < 9; i++) { use(a[i]); use(a[i]); }
}
