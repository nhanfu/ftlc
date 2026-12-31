int f(unsigned x) {
  if ((x - 0) <= 0 || (x - 1) <= 0) return 1;
  return 0;
}
int main(void) { return f(0) + f(1) + f(7); }
