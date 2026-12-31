extern void exit(int);
__attribute__((noreturn)) void die(int c) { exit(c); }
int f(int x) {
  int s = 0;
  if (x) die(2);
  s = x + 3;
  return s;
}
int main(void) { return f(1); }
