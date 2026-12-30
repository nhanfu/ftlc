long lt64(long a, long b) {
  if (a < b) return 1;
  return 0;
}
int main(int argc, char **argv) { return (int)lt64(argc, 3); }
