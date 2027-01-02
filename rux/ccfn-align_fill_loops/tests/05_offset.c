static int a[4096];
void f(int v) { for (int i = 3; i < 4001; i++) a[i] = v; }
int main(void) { f(5); return a[2] + a[3] + a[4000] + a[4001]; }
