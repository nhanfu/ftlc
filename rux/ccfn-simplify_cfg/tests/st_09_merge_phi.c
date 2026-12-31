int f(int x) {
  int r;
  if (x) r = 1;
  else r = 2;
  if (x > 5) r = r + 1;
  return r;
}
int main(void) { return f(3) + f(9); }
