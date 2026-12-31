int f(void) {
  switch (3) {
    case 1: return 1;
    case 3: return 9;
    default: return 0;
  }
}
int main(void) { return f(); }
