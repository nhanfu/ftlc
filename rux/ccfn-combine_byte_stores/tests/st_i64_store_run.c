/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned char *p, unsigned long long x) {
  *(unsigned long long *)p = x;
  p[8] = x;
  p[9] = x >> 8;
}
int main(void) { unsigned char b[10]; f(b, 0x123456789abcdef0ull); return b[0] + b[9]; }
