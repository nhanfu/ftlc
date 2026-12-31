static const int tab[8] = {-40, -20, -7, -1, 0, 3, 9, 100};
int find(int x) {
  int i;
  for (i = 0; i < 8; i++)
    if (tab[i] == x) return i;
  return -1;
}
int main(void) { return find(3) + find(-7); }
