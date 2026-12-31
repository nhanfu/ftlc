extern void exit(int);
extern void abort(void);
int f(int x) {
  switch (x) {
    case 1: exit(4);
    case 2: abort();
    default: return 0;
  }
}
int main(void) { return f(2); }
