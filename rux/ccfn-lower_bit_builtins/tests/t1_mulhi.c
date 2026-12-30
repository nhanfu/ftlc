unsigned long long umulhi64(unsigned long long a, unsigned long long b) {
  return __builtin_ftl_mulhi_u64(a, b);
}
long long smulhi64(long long a, long long b) {
  return __builtin_ftl_mulhi_s64(a, b);
}
int main(void) {
  return (int)(umulhi64(3, 5) + smulhi64(7, 9));
}
