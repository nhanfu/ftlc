extern void abort(void);
int f(int x) {
  int i = 0;
  while (1) {
    if (i == x) abort();
    i++;
  }
}
int main(void) { return f(3); }
