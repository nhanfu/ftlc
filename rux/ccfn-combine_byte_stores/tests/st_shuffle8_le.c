/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned char *p, unsigned long long x) {
  p[3] = x >> 24; p[0] = x; p[7] = x >> 56; p[1] = x >> 8;
  p[5] = x >> 40; p[2] = x >> 16; p[6] = x >> 48; p[4] = x >> 32;
}
int main(void) { unsigned char b[8]; f(b, 0x123456789abcdef0ull); return b[0] + b[7]; }
