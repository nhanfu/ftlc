union U { int i; char c; };
int main(void) {
    union U u;
    u.i = 7;
    return u.i + u.c;
}
