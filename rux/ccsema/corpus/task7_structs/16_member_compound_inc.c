struct P { int x; int y; };
int main(void) {
    struct P p = {1, 2};
    struct P *q = &p;
    q->x += 5;
    q->y++;
    return p.x + p.y;
}
