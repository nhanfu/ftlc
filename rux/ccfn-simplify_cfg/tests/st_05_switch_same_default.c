int f(int x) {
  switch (x) {
    case 1: return 5;
    case 2: return 5;
    case 3: return 9;
    default: return 7;
  }
}
int main(void) { return f(1) + f(3) + f(8); }
