union U { float f; int i; };
int f(int a) {
  union U u;
  u.f = (float)a;
  return u.i;
}
int main(void) { return f(3) & 1; }
