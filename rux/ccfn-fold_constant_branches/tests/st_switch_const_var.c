int main(int argc, char **argv) {
  int k = 2;
  int r = argc;
  switch (k) {
    case 1: r = 11; break;
    case 2: r = r + 22; break;
    case 3: r = 33; break;
  }
  return r;
}
