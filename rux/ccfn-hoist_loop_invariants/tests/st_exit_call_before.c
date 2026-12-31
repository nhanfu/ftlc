int g;
void die(void) __attribute__((noreturn));
void die(void) { for (;;) g++; }
int f(int n, int a) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (i == 100) die();
    t += a * a;
  }
  return t;
}
int main(void) { return f(5, 2); }
