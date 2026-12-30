union U { int i; struct { int a; int b; } s; };
int main(void) {
    union U u;
    u.s.b = 5;
    u.i = 2;
    return u.s.b + u.i;
}
