struct S { char name[4]; int n; };
int main(void) { struct S s = {"hi", 3}; return s.name[1] + s.n; }
