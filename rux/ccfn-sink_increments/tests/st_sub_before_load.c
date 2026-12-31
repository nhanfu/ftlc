int a[64];
int f(int i) {
  int j = i - 2;
  int v = a[i];
  return v + a[j];
}
int main(void) { return f(9); }
