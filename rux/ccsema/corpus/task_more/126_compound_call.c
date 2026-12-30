static int g(void) { return 5; }
static int h(int x) { return x * 2 + 1; }
int main(void) {
  int x = 3;
  x += g();
  x *= h(x);
  x -= g() + h(2);
  x /= h(1);
  x %= 97;
  return x;
}
