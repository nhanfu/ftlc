struct p { int x; int y; long z; };
int f(int a) { struct p s; struct p t[2]; s.x = a; s.y = a + 1; s.z = a; t[0].x = s.x; t[1].y = s.y; return t[0].x + t[1].y + (int)s.z; }

struct q { char c; short h; int n; double d; };
int g(int a) { struct q v; v.c = a; v.h = a * 2; v.n = a * 3; v.d = a; struct q w = v; int *p = &w.n; return v.c + v.h + v.n + (int)v.d + *p + w.c; }
union u { int i; float f; };
int h(int a) { union u x; x.i = a; struct p s; s.x = 1; s.y = 2; s.z = 0; for (int i = 0; i < a; i++) { s.x += s.y; s.z += s.x; } return x.i + (int)s.z; }
int main(void){ return (f(3) + g(5) + h(7)) & 127; }
