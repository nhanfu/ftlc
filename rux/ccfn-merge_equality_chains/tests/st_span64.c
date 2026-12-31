volatile int sink;
long f(long x) {
  if (x == 0 || x == 63 || x == 20) sink = 1;
  return x;
}
int main(void) { return (int)f(63); }
