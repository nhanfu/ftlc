int f(int i) {
  int s = 0;
  {
    const int a[4] = {1, 2, 3, 4};
    s = a[i & 3];
  }
  return s + i;
}
int main(void) { return f(2); }
