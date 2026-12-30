int arr[8];
int f(int *p, int n) {
  int r = n;
  if (p[1] > 0) {
    if (*p < 4) return r;
    if (p[1] != 1) { r = p[1] + 3; }
  }
  if (*p > 3) {
    r = *p + 4;
  }
  if (*p == 3) r = r + 3;
  return r;
}
int main(void) { return f(arr, 3); }
