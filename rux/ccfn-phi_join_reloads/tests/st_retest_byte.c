unsigned char ub;
int f(unsigned char *p, int e, int c) {
  int r = 0;
  if (*p == e) r = *p + c;
  if (*p == e) return r + 1;
  return r + 7;
}
int main(void) { return f(&ub, 2, 3); }
