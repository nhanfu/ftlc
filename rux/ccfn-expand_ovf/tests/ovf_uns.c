int f(unsigned a, unsigned b, unsigned long c, unsigned long d) {
  unsigned r1, r2;
  unsigned long r3, r4, r5, r6;
  int o1 = __builtin_add_overflow(a, b, &r1);
  int o2 = __builtin_sub_overflow(a, b, &r2);
  int o3 = __builtin_add_overflow(c, d, &r3);
  int o4 = __builtin_sub_overflow(c, d, &r4);
  int o5 = __builtin_mul_overflow(c, d, &r5);
  int o6 = __builtin_mul_overflow(a, b, &r6);
  return o1 + o2 + o3 + o4 + o5 + o6 + (int)r1 + (int)r2 + (int)r3 + (int)r4 + (int)r5 + (int)r6;
}
int main(void) { return f(1, 2, 3, 4) & 127; }
