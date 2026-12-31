int f(int x) {
  int r;
  if (x > 1) r = 4;
  else r = 5;
  return r + (x > 3);
}
int main(void) { return f(3); }
