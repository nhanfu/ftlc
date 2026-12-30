int arr[8];
int f(int *p, int n) {
  int r = n;
  if (p[n + 2] > 9) {
  }
  if (p[n + 2] < 8) {
    if (*p > 6) {  }
    if (p[n + 2] != 5) {
      r = p[n + 2] + 1;
      return r;
    }
  }
  if (*p > 9) {
    r = p[n + 1] + 2;
    return r;
  }
  return r;
}
int main(void) { return f(arr, 3); }
