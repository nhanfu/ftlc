int main(void) {
  long a = 1000000007L;
  long b = 97L;
  long c = (a * 3L) / b;
  long d = (a * 3L) % b;
  long e = -1234567890123L;
  long f = (e / 1000003L) + (e % 1000003L);
  return (int)((c + d + f) & 255);
}
