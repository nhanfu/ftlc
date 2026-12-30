int f(int x) {
  int r = 0;
  if (x > 10) r = 5;
  if (x > 10) r = r + 7;
  return r;
}
int main(int argc, char **argv) { return f(argc); }
