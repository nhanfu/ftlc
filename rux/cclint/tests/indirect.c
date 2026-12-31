void (*fp)(double);
void (*pp)(char *);
struct o { void (*m)(double); void (*c)(char *); };
void direct(double d);
void directc(char *p);
void f(int n, const char *s, struct o *o) {
  fp(n / 2);
  (*fp)(n / 3);
  o->m(n / 4);
  direct(n / 5);
  pp(s);
  o->c(s);
  directc(s);
}
