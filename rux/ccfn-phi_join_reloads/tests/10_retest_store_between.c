int arr[8];
int f(int *p, int n) {
  int r = n;
  if (*p == 5) r = r + 1;
  if (n > 2) r = r + 2;
  if (*p == 5) return r;
  return r + 9;
}
int main(void) { return f(arr, 3); }
