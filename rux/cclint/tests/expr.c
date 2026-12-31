struct p { int x; int y; };

int f(int a, int b, struct p *q, int *v) {
  int r = 0;
  if (a == a) r++;
  if (a != a) r++;
  if (a - a) r++;
  if ((a ^ a) == 0) r++;
  if (a || !a) r++;
  if (!b && b) r++;
  if (a & 0) r++;
  if (q->x == q->x) r++;
  if (v[0] == v[0]) r++;
  if (v[a++] == v[a++]) r++;
  if (a + 1 == a + 1) r++;
  q->x = q->x;
  v[1] = v[1];
  a = (a);
  r = b ? a : a;
  if (r > 0) r = 1; else r = 1;
  if (r) { } else { }
  if (a = 1) r = 0;
  if ((a = 1)) r = 0;
  if (q->y = b) r = 0;
  while (v[0] = a) break;
  if (a = b, b) r = 0;
  if (a == 1) r = 1;
  else if (a == 2) r = 2;
  else if (a == 1) r = 3;
  return r;
}
