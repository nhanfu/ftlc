struct P { int a; int b; };
struct P rec(int n) {
  struct P r;
  if (n <= 0) { r.a = 0; r.b = 1; return r; }
  r = rec(n - 1);
  r.a += n;
  return r;
}
int main(void) { struct P v = rec(4); return v.a + v.b; }
