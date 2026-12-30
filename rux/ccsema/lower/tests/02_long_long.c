unsigned long long mix64(unsigned long long a, unsigned long long b) {
  unsigned long long x = (a << 40) ^ (b >> 3);
  x += a * b;
  x = (x / 17ULL) + (x % 1000ULL);
  return x;
}
long long neg(long long a, long long b) {
  long long q = a / b;
  long long r = a % b;
  return (q << 4) + r;
}
int main(void) {
  unsigned long long u = mix64(123456789ULL, 987654321ULL);
  long long n = neg(-1234567890123LL, 77LL);
  long long c = (long long)(int)u + n;
  return (int)((u ^ (u >> 32)) & 255ULL) + (int)(c & 127LL);
}
