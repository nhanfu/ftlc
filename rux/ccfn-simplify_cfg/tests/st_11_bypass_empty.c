int f(int x) {
  int r = 0;
  if (x > 1) { } else { r = 2; }
  return r + x;
}
int main(void) { return f(3); }
