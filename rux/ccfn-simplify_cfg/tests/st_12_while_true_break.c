int f(int x) {
  while (1) {
    if (x) break;
    x = x - 1;
  }
  return x;
}
int main(void) { return f(0) + f(3); }
