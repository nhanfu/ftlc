int g;
int f(int k, int *p) {
  switch (k) {
    case 0: *p = 10; break;
    case 1: *p = 11; break;
    case 2: *p = 12; break;
    case 3: *p = 13; break;
    case 4: *p = 14; break;
    default: *p = 15; break;
  }
  return *p + g;
}
int main(void) { int x = 0; return f(2, &x); }
