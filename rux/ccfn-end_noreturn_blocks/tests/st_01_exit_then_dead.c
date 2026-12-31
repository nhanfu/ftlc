extern void exit(int);
int f(int x) {
  if (x) {
    exit(3);
    return 1;
  }
  return 2;
}
int main(void) { return f(0); }
