struct P { int x; int y; };
int get(struct P *p) { return p->x + p->y; }
int main(void) {
    struct P p = {3, 4};
    return get(&p);
}
