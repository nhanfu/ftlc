
long walk(long *tab, long n) {
  long s = 0;
  long p = 1;
  while (p < n) {
    s += tab[p];
    p = p * 3 + (tab[p] < 3);
  }
  return s;
}
int main(void) {
  long tab[256];
  return walk(tab, 100) == 0;
}
