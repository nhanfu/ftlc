struct P { int x; int y; };
int main(void) { struct P p = { .y = 2, .x = 1 }; return p.x; }
