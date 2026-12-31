static const long tabl[12] = {2, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400, 204800, 409600};
__attribute__((noinline)) int findl(long x) {
  int i = 0;
  do {
    if (tabl[i] == x) return i;
    i = i + 1;
  } while (i < 12);
  return -1;
}
int main(int argc, char **argv) { return findl(argc) + (argv != 0); }
