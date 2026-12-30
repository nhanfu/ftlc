struct P { int x; int y; };
union U { struct P p; long l; };
union U f(union U u) { u.p.y += 2; return u; }
int main(void) { union U a; a.p.x = 4; a.p.y = 5; return f(a).p.y; }
