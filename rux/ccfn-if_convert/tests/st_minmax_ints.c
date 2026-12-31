int f(int a, int b) {
  int mn, mx;
  if (a < b) { mn = a; mx = b; } else { mn = b; mx = a; }
  return mx - mn;
}
int main(void) { return f(3, 8); }
