int main(void) {
  unsigned int a = -(unsigned int)1;
  long b = -(unsigned short)3;
  long c = -(_Bool)1;
  long d = -(signed char)-128;
  unsigned long e = -(unsigned long)5;
  return (int)(a == 4294967295u && b == -3 && c == -1 && d == 128 && e == 18446744073709551611ul);
}
