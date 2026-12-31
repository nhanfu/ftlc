volatile int sink;
int f(unsigned char c) {
  if (c == 1 || c == 2 || c == 4) sink = 1;
  return c;
}
int main(void) { return f(2); }
