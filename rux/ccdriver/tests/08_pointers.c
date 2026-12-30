int sum(int *p, int n) {
  int s = 0;
  for (int i = 0; i < n; i++) s += p[i];
  return s;
}
int main(void) {
  int a[6];
  for (int i = 0; i < 6; i++) a[i] = i * 3 - 2;
  int *p = a;
  int x = *p + *(p + 3);
  return (sum(a, 6) + x) & 255;
}
