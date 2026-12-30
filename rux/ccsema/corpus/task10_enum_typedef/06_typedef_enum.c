typedef enum { A, B = 4, C } E;
typedef E F;
int f(F v) { return (int)v + A; }
int main(void) {
  E e = C;
  F q = B;
  return f(e) + (int)q;
}
