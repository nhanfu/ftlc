int f(int c, int i) {
  int a[4];
  if (c) a[2] = 9;
  else a[2] = 9;
  return a[i & 3];
}
int main(void) { return f(0, 2); }
