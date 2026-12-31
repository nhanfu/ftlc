int f(int i) {
  const int a[4] = {5, 6, 7, 8};
  const int *p = a + i;
  return *p;
}
int main(void) { return f(2); }
