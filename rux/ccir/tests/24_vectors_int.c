void vsum(int *d, const int *a, const int *b, int n) {
  for (int i = 0; i < n; i++) d[i] = a[i] + b[i];
}
int dot(const int *a, const int *b, int n) {
  int s = 0;
  for (int i = 0; i < n; i++) s += a[i] * b[i];
  return s;
}
void fill(int *a, int n) { for (int i = 0; i < n; i++) a[i] = i * 3; }
int main(void) {
  int a[16], b[16], d[16];
  fill(a, 16);
  for (int i = 0; i < 16; i++) b[i] = 17 - i;
  vsum(d, a, b, 16);
  return d[5] + dot(a, b, 16);
}
