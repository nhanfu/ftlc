long f(void) {
  switch (5000000000L) {
    case 1: return 1;
    case 5000000000L: return 9;
    default: return 0;
  }
}
int main(void) { return (int)f(); }
