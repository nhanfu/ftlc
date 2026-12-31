int f(int x) {
  int r = x;
  if (x > 0) { r = r + 1; }
  if (x > 1) { r = r * 2; }
  if (x > 2) { r = r - 3; }
  return r;
}
int main(void) { return f(4); }
