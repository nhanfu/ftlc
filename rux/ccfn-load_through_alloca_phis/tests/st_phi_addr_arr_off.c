int f(int c, int i) {
  int x[4] = {1, 2, 3, 4}, y[4] = {5, 6, 7, 8};
  int *p;
  if (c) p = x; else p = y;
  return p[2] + i;
}
int main(void) { return f(0, 1); }
