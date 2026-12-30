struct C { char a; short b; };
struct C f(struct C c) { c.a += 1; c.b += 2; return c; }
int main(void) { struct C x; x.a = 3; x.b = 4; return f(x).b; }
