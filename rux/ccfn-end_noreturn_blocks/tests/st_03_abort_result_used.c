extern void abort(void);
int f(int x) {
  int r = 0;
  if (x) { r = 5; abort(); }
  return r + 1;
}
int main(void) { return f(0); }
