enum E { NEG = -1, ZERO = 0, TWO = 2 };
int main(void) {
  enum E e = TWO;
  return NEG + TWO + e;
}
