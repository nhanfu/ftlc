int f(void) {
  int a[sizeof(int) + (1 ? 2 : 3)];
  int b[(2 || 0) ? 2 : 9];
  return (int)sizeof(a) + (int)sizeof(b);
}
int main(void) { return f(); }
