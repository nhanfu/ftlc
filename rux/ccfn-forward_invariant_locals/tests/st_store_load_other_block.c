int f(int a, int k) {
  int x = 0;
  if (k) x = a * 2;
  return x + 1;
}
int main(void) { return f(4, 1); }
