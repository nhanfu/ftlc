struct S { char a; short b; char c; };
int h(struct S s) { return s.a + s.b + s.c; }
int main(void) { struct S s; s.a = 1; s.b = -300; s.c = 7; return h(s); }
