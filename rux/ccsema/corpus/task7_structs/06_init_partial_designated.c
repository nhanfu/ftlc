struct P { int x; int y; };
int main(void) {
    struct P a = {0};
    struct P b = { .y = 5, .x = 3 };
    return a.x + b.x + b.y;
}
