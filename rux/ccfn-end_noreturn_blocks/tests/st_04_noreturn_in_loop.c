extern void abort(void);
int f(int n) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    if (i == 7) abort();
    s += i;
  }
  return s;
}
int main(void) { return f(5); }
