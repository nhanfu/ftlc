struct S { int a; int b; } s;
int f(struct S *q, int e, int c) {
  int r = 0;
  if (q->a == e) r = q->a + c;
  if (q->a == e) return r + 1;
  return r + 7;
}
int main(void) { return f(&s, 2, 3); }
