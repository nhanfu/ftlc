/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned *p, unsigned long long x) {
  p[0] = x;
  p[1] = x >> 32;
}
int main(void) { unsigned b[2]; f(b, 0x123456789abcdef0ull); return (int)(b[0] + b[1]); }
