struct P { int x; int y; };
int main(void) { struct P a = {1, 2}, b = {3, 4}; int c = 1; struct P r = c ? a : b; return r.x * 10 + r.y; }
