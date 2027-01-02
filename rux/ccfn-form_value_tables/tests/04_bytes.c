int f(const signed char *p) {
  int c = *p, r;
  if (c < -100) { r = 1; goto out; }
  if (c < 0) { r = -c; goto out; }
  if (c == 5) { r = 70000; goto out; }
  if (c > 100) { r = c - 100; goto out; }
  r = 3;
out:
  return r + 1;
}
int main(void) { signed char c = -3; return f(&c); }
