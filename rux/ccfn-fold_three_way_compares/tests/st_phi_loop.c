int f(int n, int a) {
  int c = 0;
  int i = 0;
  while (i < n) {
    c = (a > i) - (a < i);
    if (c >= 0) i = i + 1;
    else i = i + 2;
  }
  return c;
}
int main(void) { return f(10, 4); }
