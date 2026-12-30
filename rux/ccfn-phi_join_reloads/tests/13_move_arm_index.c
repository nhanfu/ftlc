int arr[8];
int f(int *p, int n) {
  int r = n;
  if (p[1] > 7) {
    if (*p == 8) { r = *p + 4; }
  }
  if (*p > 9) { r = *p + 2; }
  if (p[1] == 9) {
    r = *p * 2;
  } else {
    r = p[1] + 5;
  }
  if (*p == 9) r = r + 1;
  return r;
}
int main(void) { return f(arr, 3); }
