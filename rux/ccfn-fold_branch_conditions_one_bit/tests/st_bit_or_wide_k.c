int f(unsigned x) {
  if ((x - 0) <= 1023 || (x - 1024) <= 1023) return 1;
  return 0;
}
int main(void) { return f(2000) + f(5); }
