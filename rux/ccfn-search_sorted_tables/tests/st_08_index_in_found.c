static const int tab[8] = {2, 5, 8, 13, 21, 34, 55, 89};
int find(int x) {
  int i;
  for (i = 0; i < 8; i++)
    if (tab[i] == x) return i * 2 + 1;
  return 0;
}
int main(void) { return find(55); }
