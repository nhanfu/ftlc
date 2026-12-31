int f(unsigned x) {
  if ((x + 0) <= 3 || (x + 4294967292u) <= 3) return 1;
  return 0;
}
int main(void) { return f(2) + f(9); }
