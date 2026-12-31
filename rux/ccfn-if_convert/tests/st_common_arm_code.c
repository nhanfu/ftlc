int f(int c, int a, int b) {
  int r, s;
  if (c) { r = a * b + 1; s = r - 2; }
  else { r = a * b + 4; s = r - 3; }
  return r + s;
}
int main(void) { return f(1, 2, 3); }
