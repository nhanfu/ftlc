static const short tab[16] = {-300, -200, -100, -50, -1, 0, 1, 2, 10, 20, 40, 80, 160, 320, 640, 1280};
int find(int x) {
  int i;
  for (i = 0; i < 16; i++)
    if (tab[i] == x) return i;
  return -1;
}
int main(void) { return find(160) + find(-50); }
