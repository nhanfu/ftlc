typedef struct S S;
S *s_get(void);
struct S { int a; int b; };
int s_read(S *p) { return p->a + p->b; }
int main(void) { return s_read(s_get()); }
