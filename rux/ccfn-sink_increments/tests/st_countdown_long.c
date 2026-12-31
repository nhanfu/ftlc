long a[64];
long f(long n) {
  long k = n;
  while (k--) a[k] = k * 5;
  return a[3];
}
int main(void) { return (int)f(12); }
