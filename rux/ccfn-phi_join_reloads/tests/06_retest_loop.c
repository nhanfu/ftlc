int arr[8];
int f(int *p, int n) {
  int s = 0;
  int i = 0;
  while (i < n) {
    if (p[i] == 2) s = s + 1;
    if (p[i] == 2) s = s + 10;
    i = i + 1;
  }
  return s;
}
int main(void) { return f(arr, 3); }
