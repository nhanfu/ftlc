int f(const char *p, long n) {
  long i = n;
  while (i > 0) {
    if (p[i - 1] == 10) break;
    i--;
  }
  return 0;
}
int main(void) { return f("a\nb", 4); }
