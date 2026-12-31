volatile int sink;
int f(short s, int y) {
  if (s == 10 || s == 11 || s == 13) sink = y;
  return s + y;
}
int main(void) { return f(11, 2); }
