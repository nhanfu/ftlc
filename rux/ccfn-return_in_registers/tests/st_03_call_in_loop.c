struct P { int a; int b; };
struct P mkp(int x) { struct P r; r.a = x; r.b = x * 2; return r; }
int main(void) {
  int i, t = 0;
  for (i = 0; i < 5; i++) { struct P v = mkp(i); t += v.a + v.b; }
  return t;
}
