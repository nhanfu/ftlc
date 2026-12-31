int g;
int f(int x) {
  switch (x) {
    case 1: break;
    case 2: g = 5; break;
    default: g = 3; break;
  }
  return g + x;
}
int main(void) { return f(1) + f(2) + f(7); }
