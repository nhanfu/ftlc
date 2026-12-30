int step(int x) { return (x * 7 + 3) % 101; }
int main(void) {
  int acc = 1;
  for (int i = 0; i < 20; i++) {
    int t = step(i);
    switch (t & 3) {
      case 0: acc += t; break;
      case 1: acc -= (t >> 1); break;
      case 2: acc ^= t; break;
      default: acc = acc * 3 + (t & 7);
    }
    if (acc > 5000) acc %= 4093;
    if (acc < -5000) acc += 4093;
  }
  return (int)((unsigned)acc & 255u);
}
