struct Big { int a[5]; char c; long x; };
struct Big f(struct Big b) { b.a[2] += 1; b.x += 2; return b; }
int main(void) { struct Big s = {{1, 2, 3, 4, 5}, 6, 100}; return f(s).a[2] + f(s).x; }
