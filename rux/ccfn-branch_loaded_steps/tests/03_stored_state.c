int run(const int *t, int *st, int n) {
  for (int i = 0; i < n; i++)
    *st = t[*st] > 2 ? 1 : 0;
  return *st;
}
int main(void) { int t[4] = {3, 1, 4, 1}, s = 0; return run(t, &s, 9); }
