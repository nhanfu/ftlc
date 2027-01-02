static int cell = 7;
static int *alias = &cell;
int f(int x) {
  int v = cell;
  if (x > 0) { *alias = x; x = x + v; }
  else x = v;
  return x;
}
int main(void) { return f(3) * 100 + cell; }
