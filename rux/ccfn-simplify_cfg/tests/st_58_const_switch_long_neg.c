long f(void) {
  switch (-1L) {
    case 1: return 1;
    case -1L: return 9;
    default: return 0;
  }
}
int main(void) { return (int)f(); }
