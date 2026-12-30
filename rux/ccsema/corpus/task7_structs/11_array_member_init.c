struct S { int a[3]; int b; };
int main(void) {
    struct S s = {{1, 2, 3}, 4};
    s.a[1] = 7;
    return s.a[1] + s.b;
}
