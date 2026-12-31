int f(int n, int c) {
  int arr[4] = {1, 2, 3, 4};
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (c && i > 0) t += arr[7];
    t += i;
  }
  return t;
}
int main(void) { return f(3, 1); }
