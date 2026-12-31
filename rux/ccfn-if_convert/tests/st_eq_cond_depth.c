int g;
int f(int a, int b) {
  int r = a;
  if (a == b) r = a + b * 2;
  else if (a != 7) r = b - 3;
  return r + g;
}
int main(void) { return f(3, 3); }
