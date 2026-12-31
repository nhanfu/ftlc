int main(int argc, char **argv) {
  int k = 3;
  int r = argc;
  if (k == 3) r += 10;
  else r -= 10;
  if (k < 2) r = r * 2;
  return r;
}
