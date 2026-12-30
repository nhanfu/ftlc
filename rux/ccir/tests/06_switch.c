int dense(int x) {
  switch (x) {
    case 0: return 11; case 1: return 12; case 2: return 13; case 3: return 14;
    case 4: return 15; case 5: return 16; case 6: return 17; case 7: return 18;
    default: return -1;
  }
}
int sparse(int x) {
  switch (x) {
    case -100: return 1;
    case 3: return 2;
    case 500: return 3;
    default: return 0;
  }
}
int main(void) { return dense(5) + sparse(3) + dense(99); }
