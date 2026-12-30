int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
int sdiv(int a, int b) { return a / b; }
int srem(int a, int b) { return a % b; }
unsigned udiv(unsigned a, unsigned b) { return a / b; }
unsigned urem(unsigned a, unsigned b) { return a % b; }
int main(void) {
  int a = add(7, -3), b = sub(1, 9), c = mul(-4, 6);
  return sdiv(a, b) + srem(c, 5) + (int)udiv(123u, (unsigned)b) + (int)urem(99u, 7u);
}
