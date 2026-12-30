struct P { int a; int b; };
struct P arr[3] = { [2] = 6, [0] = 1 };
int m[2][2] = { [1] = 5 };
int main(void) { return arr[2].a + arr[0].a + m[1][0]; }
