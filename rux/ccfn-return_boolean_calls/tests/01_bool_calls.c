int is_odd(int n);
int is_even(int n) {
  if (n == 0) return 1;
  if (!is_even(n - 1)) return 0;
  return 1;
}
int is_odd(int n) {
  if (n == 0) return 0;
  if (is_odd(n - 1)) return 1;
  return 0;
}
int is_positive(int n) {
  if (n <= 0) return 0;
  return is_positive(n - 1);
}
int main(void) { return is_even(4) + is_odd(3) + is_positive(2); }
