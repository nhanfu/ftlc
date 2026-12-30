struct P { int x; int y; };
int main(void) {
    struct P a = {1, 2};
    struct P b;
    b = a;
    return b.x + b.y;
}
