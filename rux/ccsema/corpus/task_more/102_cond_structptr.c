struct P { int x; int y; };
int main(void) { struct P a = {3, 4}, b = {5, 6}; int c = 1; struct P *p = c ? &a : &b; return p->x + p->y; }
