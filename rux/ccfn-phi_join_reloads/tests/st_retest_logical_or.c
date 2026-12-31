int g;
int f(int *p, int e, int c) {
  int r = 0;
  if (c || *p == e) r = *p;
  if (*p == e) return r + 1;
  return r + 7;
}
int main(void) { return f(&g, 2, 3); }
