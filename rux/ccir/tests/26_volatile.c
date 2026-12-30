volatile int v;
int f(int a) {
  v = a;
  int x = v;
  v = x + 1;
  return v + x;
}
int main(void) { return f(10); }
