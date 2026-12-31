/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned char *p, unsigned long long x, unsigned long long y) {
  p[0] = x; p[1] = x >> 8; p[2] = x >> 16; p[3] = x >> 24;
  p[4] = y; p[5] = y >> 8; p[6] = y >> 16; p[7] = y >> 24;
  p[8] = x >> 32; p[9] = x >> 40; p[10] = x >> 48; p[11] = x >> 56;
}
int main(void) { unsigned char b[12]; f(b, 0x123456789abcdef0ull, 0x0fedcba987654321ull); return b[0] + b[11]; }
