int g;
int f(int c, int x) {
  if (c) { if (x) g = 1; }
  else { g = 2; }
  return g;
}
int main(void) { return f(1, 0) + f(0, 1); }
