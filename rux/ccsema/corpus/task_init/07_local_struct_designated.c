struct P { int x; int y; };
int main(void) { struct P p = {.y = 5}; struct P q = {.x = 1}; return p.x + p.y + q.x + q.y; }
