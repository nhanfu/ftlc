int dp(int n) {
  int s = 0;
  int t = 1;
  int i = 0;
  while (i < n) {
    s = s + i;
    t = t * 5 + s;
    i = i + 1;
  }
  return s;
}
int main(void) { return dp(6); }
