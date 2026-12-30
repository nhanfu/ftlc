enum Big { BIG0 = 3000000000, BIG1 = 5000000000 };
enum Neg { NEG0 = -3000000000 };
int main(void) {
  enum Big b = BIG0;
  enum Neg n = NEG0;
  return (int)b + (int)n;
}
