/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
unsigned char g[4];
void f(unsigned x) {
  g[0] = x; g[1] = x >> 8; g[2] = x >> 16; g[3] = x >> 24;
}
int main(void) { f(0x12345678u); return g[0] + g[3]; }
