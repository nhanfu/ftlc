int main(int argc, char **argv) {
  int a = 2;
  int b = 5;
  int r = argc;
  if (a < b) {
    if (b == 5) r = r + 3;
    else r = r - 3;
  } else r = r * 9;
  return r;
}
