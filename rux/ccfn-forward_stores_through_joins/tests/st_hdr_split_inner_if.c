int sink;
int f(int n, int *p) {
  int i = 0;
  while (i < n) {
    if (i & 2) { if (i & 1) *p = -1; else *p = 2; }
    else *p = i;
    sink += *p;
    i++;
  }
  return *p;
}
int main(void) { int a[1] = {0}; return f(7, a); }
