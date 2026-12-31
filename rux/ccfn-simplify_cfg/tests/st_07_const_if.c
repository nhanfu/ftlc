int g;
int f(int x) {
  if (1) g = x;
  else g = 2;
  return g;
}
int main(void) { return f(4); }
