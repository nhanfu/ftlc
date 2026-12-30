int main(void) {
  int x = 3;
  ((void)sizeof(x), x == 3) ? (void)0 : (void)0;
  return x;
}
