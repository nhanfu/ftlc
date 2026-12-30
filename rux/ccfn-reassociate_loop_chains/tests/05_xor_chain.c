unsigned f(unsigned n, unsigned a, unsigned b) {
  unsigned s = 0;
  for (unsigned i = 0; i < n; i++) { s = s ^ a; s = s ^ b; }
  return s;
}
int main(void) { return (int)f(10, 3, 4); }
