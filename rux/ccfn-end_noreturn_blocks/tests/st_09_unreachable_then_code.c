int f(int x) {
  if (x > 3) {
    __builtin_unreachable();
  }
  return x + 1;
}
int main(void) { return f(2); }
