struct P { int x; int y; };
struct P *idp(struct P *p) { return p; }
int main(void) { struct P q = {7, 8}; return idp(&q)->y; }
