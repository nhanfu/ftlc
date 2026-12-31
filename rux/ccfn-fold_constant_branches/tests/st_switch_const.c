int f(int x) {
  int r = x;
  switch (3) {
    case 1: r = x + 1; break;
    case 3: r = x * 3; break;
    default: r = 0;
  }
  return r;
}
int main(int argc, char **argv) { return f(argc); }
