typedef struct P { int x; int y; } P;
union U { int i; char c[4]; };
int main(void) {
    P p = {2, 3};
    P *q = &p;
    union U u = {7};
    return q->x + p.y + u.i;
}
