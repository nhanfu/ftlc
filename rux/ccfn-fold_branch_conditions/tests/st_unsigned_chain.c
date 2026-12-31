unsigned f(unsigned a, unsigned b) {
  if (a < 10u && b > 20u) return 1u;
  return 0u;
}
int main(void) { return (int)f(1u, 21u); }
