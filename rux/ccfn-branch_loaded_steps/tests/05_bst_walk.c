struct t { int key; struct t *kid[2]; };
int depth(struct t *root, int k) {
  int d = 0;
  for (struct t *p = root; p; d++) {
    struct t *a = p->kid[0], *b = p->kid[1];
    p = k < p->key ? a : b;
    if (d > 20) break;
  }
  return d;
}
int main(void) { struct t x = {1, {0, 0}}, y = {4, {&x, 0}}; return depth(&y, 0); }
