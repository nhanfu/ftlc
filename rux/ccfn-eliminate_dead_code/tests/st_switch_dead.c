int sw(int k) {
  int t = k * 13;
  int u = t - 5;
  switch (k) {
    case 0: return 10;
    case 1: return 20;
    case 2: return 30;
    case 3: return 40;
    default: return 50;
  }
}
int main(void) { return sw(3); }
