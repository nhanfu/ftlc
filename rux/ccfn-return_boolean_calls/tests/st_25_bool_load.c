_Bool flag;
int f(int n) {
  if (n <= 0) return flag;
  if (f(n - 1)) return 1;
  return 0;
}
int main(void) { return f(3); }
