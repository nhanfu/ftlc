int main(void) {
  int x = 0;
  for (int i = -5; i <= 5; i++) {
    switch (i) {
      case -5: x += 1; break;
      case -2: x += 10; break;
      case 0: x += 100; break;
      case 3: x += 1000; break;
      default: x += 2;
    }
  }
  return (x + (x >> 8)) & 255;
}
