int g;
int f(int x) {
  if (x > 1) {
    if (x > 3) g = 5;
  }
  return g + x;
}
int main(void) { return f(4); }
