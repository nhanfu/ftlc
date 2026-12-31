static int arr[4];
static const char *msg = "hello";
int f(int a) { int *p = arr + 1; const char *s = msg + 2; *p = a; return *p + arr[2] + s[0]; }
int main(void) { return f(4); }
