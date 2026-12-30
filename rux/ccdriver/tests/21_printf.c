int printf(const char *fmt, ...);
int main(void) {
  int x = 7;
  printf("x=%d f=%.1f s=%s\n", x, 2.5, "ok");
  return 3;
}
