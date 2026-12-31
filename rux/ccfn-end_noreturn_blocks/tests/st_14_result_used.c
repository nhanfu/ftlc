__attribute__((noreturn)) int fail_with(int code);
int f(int x) {
  int r = 0;
  if (x > 1) {
    r = fail_with(x);
    if (r) return r + 1;
  }
  return r;
}
int main(void) { return f(0); }
