int printf(const char *fmt, ...);
int main(void) {
  char *f = "%d %d\n";
  printf(f, 1, 2);
  return 0;
}
