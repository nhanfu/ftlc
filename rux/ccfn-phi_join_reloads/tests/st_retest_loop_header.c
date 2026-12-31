int g;
int f(int *p, int n, int e) {
  int i = 0, r = 0;
  while (*p < n) {
    if (*p == e) r = r + *p;
    if (*p == e) r = r + 1;
    i++;
    *p = *p + 1;
  }
  return r + i;
}
int main(void) { return f(&g, 4, 2); }
