int arr[8];
int f(int *p, int n) {
  int r = n;
  if (*p != 0) r = r + 1;
  if (*p != 0) r = r * 2;
  return r;
}
int main(void) { return f(arr, 3); }
