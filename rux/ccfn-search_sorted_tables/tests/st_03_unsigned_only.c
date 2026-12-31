static const unsigned int tab[8] = {1u, 5u, 100u, 1000u, 0x7ffffff0u, 0x80000001u, 0x80000002u, 0xfffffff0u};
int find(unsigned int x) {
  int i;
  for (i = 0; i < 8; i++)
    if (tab[i] == x) return i;
  return -1;
}
int main(void) { return find(1000u) + find(0x80000002u); }
