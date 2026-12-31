extern void exit(int);
int f(int x) {
  switch (x) {
    case 1: exit(4);
    case 2: return 3;
    default: break;
  }
  return 0;
}
int main(void) { return f(2); }
