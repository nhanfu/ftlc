int f(int x) {
  int r = 0;
  switch (x) {
    case 1: r = 10; break;
    case 2: break;
    case 3: r = 30; break;
    default: r = 1; break;
  }
  return r + 1;
}
int main(void) { return f(2) + f(1) + f(9); }
