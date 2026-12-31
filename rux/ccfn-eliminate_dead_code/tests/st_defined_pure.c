__attribute__((const)) int dpure(int x) { return x * 3 + 1; }
__attribute__((pure)) double dfl(double x) { return x * 0.5; }
int dp(int a) {
  int r = dpure(a);
  double d = dfl((double)a);
  return a + 2;
}
int main(void) { return dp(7); }
