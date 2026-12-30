int main(void) {
  volatile int v = 7;
  volatile char c = 8;
  volatile short s = 9;
  volatile long l = 10;
  int x = v + c + s + (int)l;
  v = x + 1;
  c = 2;
  return v + c;
}
