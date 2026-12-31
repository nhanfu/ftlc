int f(int x) {
  int r = 0;
  switch (x) {
    case 1: r = 1; break;
    case 2: r = 1; break;
    default: r = 1;
  }
  return r + x;
}
int main(int argc, char **argv) { return f(argc); }
