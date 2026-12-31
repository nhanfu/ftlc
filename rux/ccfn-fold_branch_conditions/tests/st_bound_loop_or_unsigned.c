unsigned f(unsigned x, unsigned n) {
  unsigned r = 0;
  for (unsigned i = 0; i < 4u; i++) if (x >= n || x >= 10u) r += i;
  return r;
}
int main(void) { return (int)f(3u, 7u); }
