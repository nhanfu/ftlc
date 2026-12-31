int f(unsigned long long x) {
  if ((x - 0) <= 3 || (x - 4) <= 3) return 1;
  return 0;
}
int main(void) { return f(2) + f(9); }
