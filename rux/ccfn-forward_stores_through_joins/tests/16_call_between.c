extern void ext(int *);
int f(int c, int *p) {
  if (c) { *p = 3; ext(p); } else { *p = 4; }
  return *p;
}
int main(void) { int x = 0; return f(1, &x); }
