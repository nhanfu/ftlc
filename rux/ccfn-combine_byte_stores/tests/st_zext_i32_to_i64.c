/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned char *p, unsigned x) {
  unsigned long long y = x;
  p[0] = y; p[1] = y >> 8; p[2] = y >> 16; p[3] = y >> 24;
  p[4] = y >> 32; p[5] = y >> 40; p[6] = y >> 48; p[7] = y >> 56;
}
int main(void) { unsigned char b[8]; f(b, 0x12345678u); return b[0] + b[7]; }
