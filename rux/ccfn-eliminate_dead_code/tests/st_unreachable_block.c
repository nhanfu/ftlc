extern void ext_abort(void);
int ub(int a) {
  int k = a * 11;
  if (a < 0) {
    ext_abort();
    __builtin_unreachable();
  }
  return a;
}
int main(void) { return ub(2); }
