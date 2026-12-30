int f(int a, int b, int c, int d, int k) {
  int x = k ? (a > b) - (a < b) : (c > d) - (c < d);
  return x == 1;
}
int main(void) { return f(1, 2, 3, 4, 0); }
