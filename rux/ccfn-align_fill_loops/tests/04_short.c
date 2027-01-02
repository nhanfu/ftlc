static int a[256];
void f(void) { for (int i = 0; i < 100; i++) a[i] = 9; }
int main(void) { f(); return a[99] + a[100]; }
