unsigned g;
int f(unsigned x) {
  if ((x - 0) <= 7 || (x - 8) <= 7) return 1;
  return 0;
}
int main(void) { g = f(9); return f(2) + f(20); }
