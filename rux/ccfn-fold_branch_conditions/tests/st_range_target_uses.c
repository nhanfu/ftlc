unsigned f(unsigned a) {
  if (a >= 4u && a < 8u) return a - 4u;
  return 0u;
}
int main(void) { return (int)f(5u); }
