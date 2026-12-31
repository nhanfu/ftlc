int sink;
void touch(void);
int f(int n, int *p) {
  int i = 0;
  *p = 0;
  while (i < n) {
    touch();
    if (i & 1) *p = i; else *p = -i;
    i++;
  }
  return *p;
}
void touch(void) { sink++; }
int main(void) { int a = 0; return f(4, &a); }
