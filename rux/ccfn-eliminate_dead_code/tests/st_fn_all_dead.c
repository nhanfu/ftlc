int ad(int a, int b) {
  int x = a * 5;
  int y = b + x;
  int z = y ^ a;
  return 0;
}
int main(void) { return ad(1, 2); }
