int g, h, k, a;
int f(int x, int c) {
  int t = g * 2;
  switch (c) {
    case 1: h = t; break;
    case 2: k = 4; break;
    case 3: a = 9; break;
    default: a = 1; break;
  }
  return h + k + a;
}
int main(void) { return f(1, 1); }
