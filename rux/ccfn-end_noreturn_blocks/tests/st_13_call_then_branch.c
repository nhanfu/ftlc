extern void exit(int);
int f(int x, int y) {
  if (x) {
    exit(1);
    if (y) return 2;
    return 3;
  }
  return 4;
}
int main(void) { return f(0, 1); }
