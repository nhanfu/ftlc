struct P { int x; int y; };
struct P p = { .y = 2, .x = 1 };
int a[4] = { [2] = 5 };
int main(void) { return p.x + a[2]; }
