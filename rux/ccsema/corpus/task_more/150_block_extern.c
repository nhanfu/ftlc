int twice(int x) { return x * 2; }
int main(void) {
  int twice(int);
  extern int helper(int);
  return twice(5);
}
int helper(int x) { return x + 1; }
