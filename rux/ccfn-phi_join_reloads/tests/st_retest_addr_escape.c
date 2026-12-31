int g;
void touch(int *p);
int f(int *p, int e, int c) {
  int r = 0;
  if (*p == e) { touch(p); r = *p + c; }
  if (*p == e) return r + 1;
  return r + 7;
}
void touch(int *p) { *p = *p + 1; }
int main(void) { return f(&g, 2, 3); }
