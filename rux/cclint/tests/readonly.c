struct s { const int a; int b; };
int *pa; const int gc = 1;
void f(const int *p, const int c, struct s *q, const char *const names[], int *const ip, const struct s *cs, const int arr[]) {
  c = 2;
  q->a = 1;
  p = pa;
  --c;
}
