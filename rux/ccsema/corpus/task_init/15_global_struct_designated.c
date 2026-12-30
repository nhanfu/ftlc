struct P { int x; int y; };
struct P g = {.y = 5, .x = 3};
int main(void) { return g.x + g.y; }
