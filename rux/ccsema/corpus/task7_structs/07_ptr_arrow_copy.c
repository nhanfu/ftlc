struct P { int x; int y; };
int main(void) {
    struct P a = {1, 2};
    struct P b = a;
    struct P *q = &b;
    q->x = 9;
    return a.x + b.x + q->y;
}
