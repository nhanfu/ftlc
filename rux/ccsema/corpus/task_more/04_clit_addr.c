struct P { int x; int y; };
int main(void) { struct P *p = &(struct P){3, 4}; return p->x + p->y; }
