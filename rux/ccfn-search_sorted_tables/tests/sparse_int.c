static const int tab[16] = {3, 300, 700, 1100, 1500, 1900, 2300, 2700, 3100, 3500, 3900, 4300, 4700, 5100, 5500, 5900};
__attribute__((noinline)) int find_a(int x) {
  int i = 0;
  do {
    if (tab[i] == x) return i;
    i = i + 1;
  } while (i < 16);
  return -1;
}
int main(int argc, char **argv) { return find_a(argc) + (argv != 0); }
