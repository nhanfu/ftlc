int f(int x) {
  if ((x & 1) && x > 3) return 1;
  return 0;
}
int main(void) { return f(5); }
