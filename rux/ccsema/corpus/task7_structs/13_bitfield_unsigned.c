struct B { unsigned a : 3; unsigned b : 5; int c; };
int main(void) {
    struct B b;
    b.a = 1;
    b.b = 2;
    b.c = 3;
    return (int)(b.a + b.b) + b.c;
}
