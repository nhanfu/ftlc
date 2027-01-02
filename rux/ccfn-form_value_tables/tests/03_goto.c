int f(int x) {
  int c = x & 15, r, s;
  if (c < 3) { r = c * 7; s = 1; goto out; }
  if (c < 9) { r = 100 - c; s = 2; goto out; }
  if (c == 11) { r = 5; s = 2; goto out; }
  if (c < 14) { r = c ^ 3; s = 3; goto out; }
  r = -1; s = 400;
out:
  return r * 1000 + s;
}
int main(void) { return f(13) & 255; }
