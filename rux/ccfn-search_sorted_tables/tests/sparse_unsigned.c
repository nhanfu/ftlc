static const unsigned int tabu[16] = {5u, 300u, 700u, 1100u, 1500u, 1900u, 2300u, 2700u, 3100u, 3500u, 3900u, 4300u, 4700u, 2147483700u, 3000000000u, 4000000000u};
__attribute__((noinline)) int find_u(unsigned int x) {
  int i = 0;
  do {
    if (tabu[i] == x) return i;
    i = i + 1;
  } while (i < 16);
  return -1;
}
int main(int argc, char **argv) { return find_u((unsigned int)argc * 1000u) + (argv != 0); }
