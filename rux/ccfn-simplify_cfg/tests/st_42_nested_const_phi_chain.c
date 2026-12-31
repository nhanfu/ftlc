int f(int x) {
  int r;
  if (1) {
    if (1) r = x;
    else r = 2;
  } else {
    r = 3;
  }
  return r + 1;
}
int main(void) { return f(5); }
