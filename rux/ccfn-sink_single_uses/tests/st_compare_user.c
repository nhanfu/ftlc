int g;
int f(int x) {
  int t = x + 3;
  if (t > 9) g = 1;
  else g = 2;
  return g;
}
int main(void) { return f(7); }
