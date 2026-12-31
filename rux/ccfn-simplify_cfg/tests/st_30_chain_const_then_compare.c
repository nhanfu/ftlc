int f(int x) {
  if (1) {
    if (x < 3) return 1;
    return 0;
  }
  return 2;
}
int main(void) { return f(2) + f(4); }
