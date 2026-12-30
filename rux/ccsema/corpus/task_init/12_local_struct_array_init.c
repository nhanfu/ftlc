struct S { int a[3]; int b; };
int main(void) { struct S s = {{1, 2, 3}, 4}; return s.a[1] + s.b; }
