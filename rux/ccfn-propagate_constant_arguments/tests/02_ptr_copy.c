int f(int *p, int c) {
  int x = *p;
  if (c) return x;
  return x + 1;
}
int main(void) {
  int v = 3;
  return f(&v, 1);
}
