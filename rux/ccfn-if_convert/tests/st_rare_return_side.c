int f(int c, int a) {
  int r = a;
  if (c == 999) r = a / 0 + 1;
  if (c > 3) r = a * 5;
  return r;
}
int main(void) { return f(5, 2); }
