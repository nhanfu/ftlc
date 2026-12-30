int pick(int x, int flag) {
  if (flag) return x + 1;
  return x - 1;
}
int main(int argc, char **argv) { return pick(argc, 1) + pick(argc, 0); }
