int arr[8];
int f(int *p, int n) {
  int r = n;
  if (p[1] != 7) {
    if (*p == 8) return r;
    if (*p != 0) {
      if (*p != 7) {
      }
      if (*p != 7) r = r + 3;
    }
    if (p[1] > 6) return r;
  }
  if (*p > 2) return r;
  return r;
}
int main(void) { return f(arr, 3); }
