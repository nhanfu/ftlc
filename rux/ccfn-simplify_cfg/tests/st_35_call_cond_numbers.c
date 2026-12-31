int h(int x);
int f(int x) {
  if (h(x)) return 1;
  return 2;
}
int h(int x) { return x & 1; }
int main(void) { return f(3); }
