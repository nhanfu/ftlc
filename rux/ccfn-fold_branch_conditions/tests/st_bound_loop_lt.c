int f(int x, int n) {
  int r = 0;
  for (int i = 0; i < 4; i++) if (x < n && x < 10) r += i;
  return r;
}
int main(void) { return f(3, 7); }
