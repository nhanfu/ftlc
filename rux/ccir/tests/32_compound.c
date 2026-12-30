int f(int a, int b, unsigned u) {
  a += b; a -= 3; a *= 2; a /= 5; a %= 7;
  b &= a; b |= 8; b ^= 3; b <<= 2; b >>= 1;
  u += 10u; u *= 3u; u >>= 1;
  return a + b + (int)u;
}
int main(void) { return f(100, -7, 9u); }
