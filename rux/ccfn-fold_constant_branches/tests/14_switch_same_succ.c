int f(int x) {
  switch (x) {
    case 1: return 7;
    case 2: return 7;
    default: return 7;
  }
}
int g(int x) {
  int r;
  switch (x) {
    case 1: r = 5; break;
    default: r = 5;
  }
  return r;
}
int main(void) { return f(1) + g(1); }
