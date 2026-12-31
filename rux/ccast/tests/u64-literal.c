int main(void) {
  unsigned long a = 18446744073709551615;
  unsigned long b = 0xffffffffffffffffu;
  unsigned long c = 0xffffffffffffffff;
  int k = 0xffffffffffffffff > 0;
  int m = (int)sizeof(0xffffffffffffffffu);
  return (int)(a / 3);
}
