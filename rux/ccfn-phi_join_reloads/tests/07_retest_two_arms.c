int arr[8];
int f(int *p, int k) {
  int r = 0;
  if (k > 2) { r = 1; } else if (*p == 4) { r = 2; }
  if (*p == 4) return r + 10;
  return r;
}
int main(void) { return f(arr, 3); }
