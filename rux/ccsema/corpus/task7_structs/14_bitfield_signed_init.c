struct B { int a : 20; int b : 12; };
int main(void) {
    struct B b = {1, 2};
    return b.a + b.b;
}
