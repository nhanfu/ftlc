int ext(int);
int f(int a) {
  int x = a & 15;
  int y = ext(a);
  return y + x;
}
int main(void) { return f(11); }
