struct P { int x; int y; };
int main(void) { struct P *p = (struct P[]){{1, 2}, {3, 4}}; return p[1].x * 10 + p[0].y; }
