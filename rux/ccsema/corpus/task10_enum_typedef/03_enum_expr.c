enum Flags { F0 = 1 << 0, F1 = 1 << 1, F2 = F0 | F1, F3 = F2 + 1 };
int main(void) {
  enum Flags f = F3;
  return f + F0;
}
