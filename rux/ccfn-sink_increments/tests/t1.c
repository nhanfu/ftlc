int a[8];
int f(int *p, int n) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    s += *p++;
    (*p)++;
    ++p;
  }
  return s;
}
int main(void) {
  int x = 5;
  a[0] = ++x; a[1] = x++; a[2] = --x; a[3] = x--;
  return f(a, 3) + x;
}
