int g;
int f(int a) {
  int x = a + 1;
  g = x;
  return a * 2;
}
int main(void) { return f(7); }
