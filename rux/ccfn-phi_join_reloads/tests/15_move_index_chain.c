int arr[8];
int f(int *p, int n) {
  int r = n;
  if (p[1] == 5) return r;
  if (p[n + 1] != 8) {
    if (*p > 7) {
      r = *p * 2;
    }
    if (*p != 7) r = r + 3;
  }
  if (*p == 2) {
    r = p[n + 1] * 2;
  }
  if (*p != 2) r = r + 3;
  return r;
}
int main(void) { return f(arr, 3); }
