static int s = 7;
int *p = &s;
int main(void) {
  static int t = 3;
  *p = *p + 1;
  t = t * 2;
  return s + t;
}
