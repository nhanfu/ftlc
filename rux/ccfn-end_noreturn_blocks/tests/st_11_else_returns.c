extern void exit(int);
int f(int x) {
  if (x) {
    exit(1);
  } else {
    return 0;
  }
  return 5;
}
int main(void) { return f(0); }
