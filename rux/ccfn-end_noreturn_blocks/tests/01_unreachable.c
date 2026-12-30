extern void abort(void);
int f(int x) {
  if (x) { __builtin_unreachable(); return 1; }
  return 2;
}
int g(int x) {
  if (x) { abort(); return 3; }
  return 4;
}
int main(void) { return f(0) + g(0); }
