volatile int sink;
long f(long x) {
  if (x == 10 || x == 12 || x == 17 || x == 20) sink = 1;
  return x;
}
int main(void) { return (int)f(12); }
