struct Big { long a[8]; };
void copy(struct Big *d, const struct Big *s) { __builtin_memcpy(d, s, sizeof(*d)); }
int pop(unsigned x) { return __builtin_popcount(x); }
int clz(unsigned x) { return __builtin_clz(x); }
int ctz(unsigned x) { return __builtin_ctz(x); }
int pop64(unsigned long x) { return __builtin_popcountll(x); }
int clz64(unsigned long x) { return __builtin_clzll(x); }
int main(void) {
  struct Big a = {{1,2,3,4,5,6,7,8}}, b;
  copy(&b, &a);
  return (int)b.a[3] + pop(0x1234u) + clz(1u) + ctz(8u) + pop64(3ul) + clz64(2ul);
}
