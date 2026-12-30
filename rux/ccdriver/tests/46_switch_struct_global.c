int printf(const char *fmt, ...);
struct State { int mode; int acc; double scale; };
struct State gs = { 0, 1, 1.0 };
int step(struct State *s, int x) {
  switch (s->mode) {
    case 0: s->acc += x; s->mode = 1; break;
    case 1: s->acc -= x; s->mode = 2; break;
    case 2: s->acc = s->acc * 2 + x; s->mode = (x & 1) ? 0 : 3; break;
    default: s->acc ^= x; s->mode = 0; break;
  }
  s->scale += 0.25;
  return s->acc;
}
int main(void) {
  for (int i = 0; i < 7; i++) {
    int r = step(&gs, i + 1);
    printf("%d:%d:%.2f ", gs.mode, r, gs.scale);
  }
  printf("| %d\n", gs.acc);
  return (gs.acc + (int)(gs.scale * 4.0)) & 127;
}
