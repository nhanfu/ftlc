int main(int argc, char **argv) {
  int k = 2;
  switch (k) {
  case 1: return argc + 10;
  case 2: return argc + 20;
  default: return argc + 30;
  }
}
