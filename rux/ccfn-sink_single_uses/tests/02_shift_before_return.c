int h(int a) {
  int x = (a ^ 5) << 2;
  int y = a | x;
  return y;
}
int main(void) { return h(3); }
