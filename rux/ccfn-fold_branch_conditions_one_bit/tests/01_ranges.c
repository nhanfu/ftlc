int range(unsigned x) {
  if ((x - 0) <= 3 || (x - 4) <= 3) return 1;
  return 0;
}
int not_range(unsigned x) {
  if ((x - 0) <= 7 || (x - 8) <= 7) return 1;
  return 0;
}
int main(void) { return range(2) + not_range(9); }
