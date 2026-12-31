int g;
int ext(int x);
int f(int n) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    t += g * 2;
    t += ext(i);
  }
  return t;
}
int ext(int x) { g = x; return x; }
int main(void) { return f(3); }
