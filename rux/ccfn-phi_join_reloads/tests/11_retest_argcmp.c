int arr[8];
int f(int *p, int n) {
  int r = 0;
  if (*p == n) r = n;
  if (*p == n) return r + 1;
  return r;
}
int main(void) { return f(arr, 3); }
