int f(int i) {
  const int a[6] = {7, 7, 7, 7, 7, 7};
  return a[i & 3] + a[(i + 1) & 3];
}
int main(void) { return f(2); }
