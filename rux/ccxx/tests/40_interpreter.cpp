#include <stdio.h>
#include <string.h>
#include <stdint.h>
struct Matrix {
  static constexpr int N = 4;
  double a[N][N];
  Matrix() { for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) a[i][j] = 0; }
  static Matrix identity() { Matrix m; for (int i = 0; i < N; i++) m.a[i][i] = 1; return m; }
  Matrix operator*(const Matrix &o) const { Matrix r; for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) for (int k = 0; k < N; k++) r.a[i][j] += a[i][k] * o.a[k][j]; return r; }
  double trace() const { double t = 0; for (int i = 0; i < N; i++) t += a[i][i]; return t; }
};
class Interp {
  struct Ins { uint8_t op; int32_t arg; };
  Ins code[64]; int n = 0; long stack[64]; int sp = 0;
public:
  enum Op : uint8_t { PUSH, ADD, MUL, DUP, JNZ, SUB, SWAP, HALT };
  void emit(Op o, int32_t a = 0) { code[n].op = o; code[n].arg = a; n++; }
  long run() {
    int pc = 0;
    for (;;) {
      const Ins &i = code[pc++];
      switch (i.op) {
        case PUSH: stack[sp++] = i.arg; break;
        case ADD: sp--; stack[sp - 1] += stack[sp]; break;
        case MUL: sp--; stack[sp - 1] *= stack[sp]; break;
        case SUB: sp--; stack[sp - 1] -= stack[sp]; break;
        case DUP: stack[sp] = stack[sp - 1]; sp++; break;
        case SWAP: { long t = stack[sp - 1]; stack[sp - 1] = stack[sp - 2]; stack[sp - 2] = t; } break;
        case JNZ: if (stack[--sp]) pc = i.arg; break;
        case HALT: return stack[sp - 1];
      }
    }
  }
};
static uint32_t fnv(const char *s) { uint32_t h = 2166136261u; for (; *s; ++s) { h ^= (unsigned char)*s; h *= 16777619u; } return h; }
struct HashMap {
  struct E { char key[12]; int val; bool used; } e[32] = {};
  int &at(const char *k) { uint32_t h = fnv(k) % 32; while (e[h].used && strcmp(e[h].key, k)) h = (h + 1) % 32; if (!e[h].used) { e[h].used = true; strncpy(e[h].key, k, 11); } return e[h].val; }
};
int main() {
  Matrix m = Matrix::identity();
  for (int i = 0; i < Matrix::N; i++) m.a[i][(i + 1) % Matrix::N] += 0.5;
  Matrix p = m * m * m;
  printf("%.4f %.4f\n", m.trace(), p.trace());
  Interp it;
  it.emit(Interp::PUSH, 1); it.emit(Interp::PUSH, 10);
  it.emit(Interp::DUP); it.emit(Interp::PUSH, 0); it.emit(Interp::ADD);
  it.emit(Interp::SWAP); it.emit(Interp::PUSH, 1); it.emit(Interp::SUB);
  it.emit(Interp::SWAP);
  it.emit(Interp::HALT);
  printf("%ld\n", it.run());
  HashMap hm;
  const char *words[] = {"a", "bb", "a", "ccc", "bb", "a"};
  for (auto w : words) ++hm.at(w);
  printf("%d %d %d %d %u\n", hm.at("a"), hm.at("bb"), hm.at("ccc"), hm.at("zz"), fnv("hello"));
  return 0;
}
