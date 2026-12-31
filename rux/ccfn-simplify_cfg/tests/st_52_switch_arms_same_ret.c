int f(int x, int y) {
  switch (x) {
    case 1: return y;
    case 2: return y;
    default: return y + 1;
  }
}
int main(void) { return f(1, 4) + f(3, 5); }
