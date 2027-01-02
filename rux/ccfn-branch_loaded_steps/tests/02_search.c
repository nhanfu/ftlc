struct node { struct node *l, *r; int key, val; };
struct node *find(struct node *n, int k, int steps) {
  for (int i = 0; i < steps; i++)
    n = k < n->key ? n->l : n->r;
  return n;
}
int main(void) {
  struct node a = {0, 0, 5, 1};
  a.l = &a; a.r = &a;
  return find(&a, 3, 4)->val;
}
