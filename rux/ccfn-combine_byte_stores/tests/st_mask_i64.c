/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
void f(unsigned char *p, unsigned long long x) {
  p[0] = x & 255; p[1] = (x >> 8) & 255; p[2] = (x >> 16) & 255; p[3] = (x >> 24) & 255;
}
int main(void) { unsigned char b[4]; f(b, 0x123456789abcdef0ull); return b[0] + b[3]; }
