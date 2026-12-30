int f(int x) {
  switch (x) {
    case 0 ... 4: return 1;
    case 5 ... 9: return 2;
    case 20: return 3;
    default: return 4;
  }
}
int main(void) { return f(3) + f(7) + f(20) + f(99); }
