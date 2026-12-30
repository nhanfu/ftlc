struct P { int x; int y; };
int main(void) { return ((struct P){1, 2}).y; }
