struct P { int x; int y; };
int main(void) { struct P a[2] = {{1, 2}, {3, 4}}; struct P b[2]; b[1] = a[0]; return b[1].x + a[1].y; }
