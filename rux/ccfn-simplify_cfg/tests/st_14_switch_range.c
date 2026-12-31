int f(int x) {
  switch (x) {
    case 1: case 2: case 3: return 4;
    case 4: return 4;
    default: return 0;
  }
}
int main(void) { return f(2) + f(4) + f(9); }
