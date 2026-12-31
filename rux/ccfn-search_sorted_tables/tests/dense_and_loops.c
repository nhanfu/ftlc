static const int tab[16] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31};
__attribute__((noinline)) int find_a(int x) {
  int i = 0;
  do {
    if (tab[i] == x) return i;
    i = i + 1;
  } while (i < 16);
  return -1;
}
__attribute__((noinline)) int find_b(int x) {
  int i = 0;
  while (i < 16) {
    if (tab[i] == x) return i;
    i++;
  }
  return -1;
}
__attribute__((noinline)) int find_c(int x) {
  int i;
  for (i = 0; i < 16; i++) {
    if (tab[i] == x) return i;
    x = x + 0;
  }
  return -1;
}
int main(int argc, char **argv) { return find_a(argc) + find_b(argc) + find_c(argc) + (argv != 0); }
