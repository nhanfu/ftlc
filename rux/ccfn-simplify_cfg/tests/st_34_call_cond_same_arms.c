int h(int x);
int f(int x) {
  int r = 0;
  if (h(x)) r = 1;
  else r = 1;
  return r;
}
int h(int x) { return x & 1; }
int main(void) { return f(3); }
