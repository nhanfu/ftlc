struct S;
struct S *p;
struct S { int x; };
int main(void) { struct S s; s.x = 1; p = &s; return p->x; }
