static const int tabn[12] = {-900, -500, -100, 0, 250, 600, 900, 1300, 1800, 2400, 3100, 4000};
__attribute__((noinline)) int find_ne(int x) {
  int i = 0;
  do {
    if (tabn[i] != x) {
      i = i + 1;
    } else return i;
  } while (i < 12);
  return -1;
}
int main(int argc, char **argv) { return find_ne(argc * 100 - 1) + (argv != 0); }
