int f(int x) {
  int r = 0;
  switch (x) {
    case 0: int t = 3; r += t; break;
    default: int u = 4; r = u; break;
  }
  return r;
}
int main(void) { return f(0) + f(1); }
