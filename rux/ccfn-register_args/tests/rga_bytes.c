struct B { char a; short b; int c; };
int takeb(struct B v) { return v.a + v.b + v.c; }
int main(void) { struct B v; v.a = 1; v.b = 2; v.c = 3; return takeb(v); }
