struct P { char c; int x; };
int main(void) {
    struct P p = {1, 2};
    return p.c + p.x;
}
