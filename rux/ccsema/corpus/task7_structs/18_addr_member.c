struct S { int a; int b; };
int main(void) {
    struct S s;
    int *p = &s.b;
    *p = 7;
    return s.a + s.b;
}
