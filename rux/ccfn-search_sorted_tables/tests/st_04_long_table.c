static const long tab[8] = {-9000000000L, -1L, 0L, 7L, 42L, 1000000L, 5000000000L, 9000000000L};
int find(long x) {
  int i;
  for (i = 0; i < 8; i++)
    if (tab[i] == x) return i;
  return -1;
}
int main(void) { return find(42L) + find(5000000000L); }
