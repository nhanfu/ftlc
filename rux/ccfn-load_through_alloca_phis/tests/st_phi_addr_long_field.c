struct T { char c; long v; };
long f(int c) {
  struct T s = {1, 20}, t = {2, 30};
  struct T *p;
  if (c) p = &s; else p = &t;
  return p->v + p->c;
}
int main(void) { return (int)f(0); }
