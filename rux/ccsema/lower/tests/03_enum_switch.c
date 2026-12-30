enum E { A = -5, B = 0, C = 7, D = 4000000000U, E1 = 1 };
enum Small { S0, S1 = 3, S2 };
int sw(enum E e) {
  switch (e) {
    case A: return 11;
    case B: return 22;
    case C:
    case E1: return 33;
    case D: return 44;
    default: return 55;
  }
}
int sws(enum Small s) {
  switch (s) { case S0: return 1; case S1: return 2; case S2: return 3; }
  return 0;
}
int main(void) {
  return sw(A) + sw(B) + sw(C) + sw(D) + sw((enum E)99) + sws(S0) + sws(S1) + sws(S2);
}
