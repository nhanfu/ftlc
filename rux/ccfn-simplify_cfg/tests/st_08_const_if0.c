int g;
int f(int x) {
  if (0) g = 3;
  else g = x;
  return g + 1;
}
int main(void) { return f(4); }
