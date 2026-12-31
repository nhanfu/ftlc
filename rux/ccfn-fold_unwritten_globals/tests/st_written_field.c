struct P { int a; int b; };
static struct P s = {1, 2};
void w(void) { s.b = 3; }
int f(void) { return s.b + s.a; }
int main(void) { w(); return f(); }
