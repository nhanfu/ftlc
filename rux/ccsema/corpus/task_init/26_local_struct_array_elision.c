struct P { int x; int y; };
int main(void) { struct P a[2] = {1, 2, 3, 4}; return a[1].y; }
