int main(int argc, char **argv) {
  int k = 4;
  int s = argc;
  int i = 0;
  while (i < 3) {
    if (k == 4) s += i;
    else s -= i;
    i++;
  }
  return s;
}
