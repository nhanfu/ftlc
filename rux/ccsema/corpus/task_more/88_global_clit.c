struct P { int x; int y; };
struct P *g = &(struct P){5, 6};
int main(void) { return g->x * 10 + g->y; }
