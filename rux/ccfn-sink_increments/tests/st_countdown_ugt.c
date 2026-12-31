unsigned a[64];
unsigned f(unsigned n) {
  unsigned c = n;
  while (c-- > 0) a[c] = c + 7;
  return a[1];
}
int main(void) { return (int)f(9); }
