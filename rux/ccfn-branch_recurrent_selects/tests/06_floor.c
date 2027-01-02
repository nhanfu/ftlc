unsigned f(const unsigned *a, unsigned n) {
  unsigned level = 100, under = 0;
  for (unsigned i = 0; i < n; i++) {
    unsigned next = level - a[i] + 5;
    int low = (int)next < 10;
    level = low ? 10 : next;
    under = under + low;
  }
  return level * 16 + under;
}
int main(void) { unsigned a[6] = {50, 70, 1, 2, 90, 3}; return (int)(f(a, 6) % 251); }
