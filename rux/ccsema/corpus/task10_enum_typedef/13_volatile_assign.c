int main(void) {
  volatile char c = 1;
  volatile short s = 2;
  volatile int i = 3;
  volatile long l = 4;
  c = i;
  s = l;
  i = c;
  l = s;
  return c + s + i + (int)l;
}
