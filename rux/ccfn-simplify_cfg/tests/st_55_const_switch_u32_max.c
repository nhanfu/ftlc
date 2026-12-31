int f(void) {
  switch (0xFFFFFFFFu) {
    case 0: return 1;
    case 0xFFFFFFFFu: return 9;
    default: return 0;
  }
}
int main(void) { return f(); }
