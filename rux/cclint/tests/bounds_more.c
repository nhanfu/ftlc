struct in { int v[2]; int z; };
struct out { struct in i; struct in *p; int last[3]; };
union u { int a[2]; int b[3]; };
struct w { union u u; int x; };
enum { E = 3 };
int one[1];
int *ptrs[3];
void sink(int *);
void f(struct out *o, union u *u, struct w w, int n) {
  int a[E];
  const int three = 3;
  o->i.v[2] = 0;
  o->p->v[5] = 0;
  o->last[3] = 0;
  u->a[2] = 0;
  w.u.a[2] = 0;
  a[E] = 0;
  a[three] = 0;
  one[1] = 0;
  one[2] = 0;
  ptrs[3] = 0;
  a[(int)3] = 0;
  a[(unsigned char)3] = 0;
  sink(&a[3]);
  sink(& a[4]);
  n = n & a[3];
  if (!1) a[3] = 0;
  if (1 || n) n = 0; else a[3] = 0;
  if (0 && n) a[3] = 0;
  for (; 0;) a[3] = 0;
  do a[3] = 0; while (0);
  n = sizeof a[7];
  for (int i = 0; i < 3; i++) for (int k = 0; k <= 3; k++) a[k] = i;
  for (int i = 0; i <= 3; i++) sink(&a[i]);
  for (int i = 0; i <= 3; i++) { a[i] = 0; if (n) n = 1; }
  for (int i = 0; i <= 3; i++) { a[i] = 0; continue; }
  for (int i = 0; i <= n; i++) a[i] = 0;
  for (int i = 0; i <= 3; --i) a[i] = 0;
}
