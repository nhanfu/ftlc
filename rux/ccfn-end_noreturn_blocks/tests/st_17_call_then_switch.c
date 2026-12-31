extern void exit(int);
int f(int x, int y) {
  if (x) {
    exit(1);
    switch (y) {
      case 1:
      case 2: return 5;
      case 3: return 6;
      default: return 7;
    }
  }
  return 4;
}
int main(void) { return f(0, 1); }
