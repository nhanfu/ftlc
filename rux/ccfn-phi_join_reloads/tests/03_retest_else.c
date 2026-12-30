int arr[8];
int f(int *p, int n) {
  int r;
  if (*p < 4) { r = n; } else { r = n + 7; }
  if (*p < 4) return r * 3;
  return r;
}
int main(void) { return f(arr, 3); }
