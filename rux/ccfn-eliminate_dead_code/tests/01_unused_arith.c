int f(int a, int b) {
  int x = a * b;
  int y = x + 7;
  int z = y ^ a;
  return a - b;
}
int main(void) { return f(3, 4); }
