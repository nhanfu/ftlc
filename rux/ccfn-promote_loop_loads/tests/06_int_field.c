struct S { int a; int b; };
void f(struct S *s, int n) {
    int i = 0;
    do {
        s->a = s->a + 3;
        s->b = s->a;
        i++;
    } while (i < n);
}
int main(void) { struct S s = {1, 2}; f(&s, 4); return s.b; }
