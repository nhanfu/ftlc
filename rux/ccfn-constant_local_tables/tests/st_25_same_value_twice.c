int f(int i) {
  int a[4];
  a[0] = 7;
  a[0] = 7;
  a[1] = 5;
  return a[i & 3];
}
int main(void) { return f(1); }
