int g;
int f(int x) {
  if (x > 1) { } else { }
  if (x > 2) { } else { }
  g = x;
  return g;
}
int main(void) { return f(3); }
