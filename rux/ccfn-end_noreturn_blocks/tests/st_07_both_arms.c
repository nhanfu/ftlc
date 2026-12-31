extern void exit(int);
extern void abort(void);
int f(int x) {
  if (x) { exit(1); } else { abort(); }
  return 0;
}
int main(void) { return f(1); }
