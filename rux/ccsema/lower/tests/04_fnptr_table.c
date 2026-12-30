typedef int (*op)(int);
int inc(int x) { return x + 1; }
int dbl(int x) { return x * 2; }
int neg(int x) { return -x; }
struct Entry { char tag; op f; };
struct Entry tab[3] = { {'a', inc}, {'b', dbl}, {'c', neg} };
op pick(int k) { return tab[k].f; }
int run(op fs[], int n, int x) {
  int i;
  for (i = 0; i < n; i++) x = fs[i](x);
  return x;
}
int main(void) {
  op local[3];
  local[0] = pick(0);
  local[1] = pick(1);
  local[2] = tab[2].f;
  int a = run(local, 3, 5);
  int b = tab[1].f(tab[0].f(3));
  return (a + b) & 255;
}
