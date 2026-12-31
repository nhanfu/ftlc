int g;
int f(int x) {
  if (x) g = 1;
  else g = 1;
  return g + x;
}
int main(void) { return f(2); }
