int f(int a, int b, int k) {
  int x = k ? (a > b) - (a < b) : -1;
  return x < 0;
}
int main(void) { return f(1, 2, 0); }
