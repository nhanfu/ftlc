struct P { int x; int y; };
int main(void) {
    struct P p;
    int a = sizeof p;
    int b = sizeof(struct P);
    struct P *q = &p;
    return a + b + (int)sizeof(*q);
}
