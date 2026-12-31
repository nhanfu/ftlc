extern void abort(void);
int f(int x, int y) {
  int r;
  if (x) {
    r = y + 1;
    if (y > 4) abort();
  } else {
    r = y * 2;
  }
  return r;
}
int main(void) { return f(1, 2); }
