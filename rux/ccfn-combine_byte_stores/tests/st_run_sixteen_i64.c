/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned char *p, unsigned long long x) {
  int i;
  for (i = 0; i < 16; i++) p[i] = x >> ((i & 7) * 8);
  p[16] = x; p[17] = x >> 8;
}
int main(void) { unsigned char b[18]; f(b, 0x123456789abcdef0ull); return b[0] + b[17]; }
