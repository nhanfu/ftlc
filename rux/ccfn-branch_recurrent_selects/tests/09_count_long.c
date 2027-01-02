long f(const long *a, long n) {
  long level = 100, under = 0;
  for (long i = 0; i < n; i++) {
    long next = level - a[i] + 5;
    long low = next < 10;
    under += low;
    level = low ? 10 : next;
  }
  return level * 16 + under;
}
int main(void) { long a[6] = {50, 70, 1, 2, 90, 3}; return (int)(f(a, 6) % 251); }
