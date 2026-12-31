unsigned long mix(unsigned long a, unsigned long b, int c) {
  unsigned long h = c ? __builtin_ftl_mulhi_u64(a, b) : __builtin_ftl_mulhi_u64(b, 7ul);
  return h + (unsigned long)__builtin_ftl_mulhi_s64((long)a, (long)b);
}
long sgn(long x) { return __builtin_ftl_mulhi_s64(x, -3L); }
int main(void) { return (int)(mix(5ul, 9ul, 1) + sgn(-2L)); }
