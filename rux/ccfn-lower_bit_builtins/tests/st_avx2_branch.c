int pick(int x) {
  if (__builtin_ftl_avx2()) return x * 2;
  return x + __builtin_ftl_gfni();
}
int both(int x) { return pick(x) + (__builtin_ftl_avx2() ? 10 : 20); }
int main(void) { return both(3); }
