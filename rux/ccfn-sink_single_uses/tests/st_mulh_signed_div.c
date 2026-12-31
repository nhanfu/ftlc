long m;
long f(long x) {
  long a = x * 3;
  long q = x / 6;
  m = q ^ a;
  return (int)m;
}
int main(void) { return f(100); }
