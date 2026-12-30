unsigned long long f(unsigned long long a, unsigned long long b) {
  return a * b + (a << 3) + (b >> 5) + (a / b) + (a % b) + (a < b) + (a <= b) + (a > b) + (a >= b);
}
unsigned g(unsigned a, unsigned b) { return a - b; }
int main(void) { return (int)f(1234567890123ull, 987654321ull) + (int)g(5u, 9u); }
