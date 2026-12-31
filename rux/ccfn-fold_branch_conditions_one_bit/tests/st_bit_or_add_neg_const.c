int f(unsigned x) {
  if (((x + 0u) <= 3u) || ((x + 4294967292u) <= 3u)) return 1;
  return 0;
}
int main(void) { return f(2) + f(9) + f(1073741826); }
