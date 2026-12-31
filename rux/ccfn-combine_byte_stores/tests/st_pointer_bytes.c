/* FTLC changes this file only when run with IRREF_PREP=local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg */
unsigned char G;
int main(void) {
  unsigned char b[8];
  unsigned long a = (unsigned long)&G;
  b[0] = a; b[1] = a >> 8; b[2] = a >> 16; b[3] = a >> 24;
  return b[0] + b[3];
}
