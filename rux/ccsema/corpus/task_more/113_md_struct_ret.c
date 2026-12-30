struct M { int a[2][2]; };
struct M f(struct M m) { m.a[1][0] += 5; return m; }
int main(void) { struct M x = {{{1, 2}, {3, 4}}}; return f(x).a[1][0] + f(x).a[0][1]; }
