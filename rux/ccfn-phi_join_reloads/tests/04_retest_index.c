int arr[8];
int f(int *p, int n) {
  int r = n;
  if (p[2] == 9) r = r + 4;
  if (p[2] == 9) return r - 2;
  return r;
}
int main(void) { return f(arr, 3); }
