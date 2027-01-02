static int a[4096];
void f(void) { for (int i = 0; i < 4000; i++) a[i] = 7; }
int main(void) { f(); return a[3999] + a[0]; }
