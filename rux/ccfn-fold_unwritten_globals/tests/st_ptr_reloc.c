static int x = 3;
static int *px = &x;
static const char *names[] = {"alpha", "beta", "gamma"};
int f(void) { return *px + names[1][2] + names[2][0]; }
int main(void) { return f(); }
