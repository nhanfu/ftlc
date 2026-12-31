__attribute__((noreturn)) void die(int code);
int f(int x) {
  if (x) { die(2); }
  return 7;
}
int main(void) { return f(1); }
