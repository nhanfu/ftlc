int g;
extern int ext(int);
int f(int x) {
  int n = -x;
  int m = ~x;
  g = ext(3);
  return n + m + g;
}
int main(void) { return f(4); }
