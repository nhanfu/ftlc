static int x = 3;
static int *arr[2] = {&x, &x};
int f(void) { int *q = (int *)arr; return q[1]; }
int main(void) { return f(); }
