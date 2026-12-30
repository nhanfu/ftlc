int lt(int a, int b) {
  if (a < b) return 1;
  return 0;
}
int ge(int a, int b) {
  if (a < b) return 0;
  return 1;
}
int main(int argc, char **argv) { return lt(argc, 3) + 2 * ge(argc, 5); }
