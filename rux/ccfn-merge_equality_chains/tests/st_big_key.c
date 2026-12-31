volatile int sink;
long f(long x) {
  if (x == 1000000000000001L || x == 1000000000000002L || x == 1000000000000005L) sink = 1;
  return x;
}
int main(void) { return (int)f(3); }
