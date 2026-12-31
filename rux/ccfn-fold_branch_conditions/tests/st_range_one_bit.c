int f(unsigned a) {
  if (a == 4u || a == 5u) return 1;
  return 0;
}
int main(void) { return f(5u); }
