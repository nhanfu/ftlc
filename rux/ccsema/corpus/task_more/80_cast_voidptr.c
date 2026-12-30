int main(void) { int x = 5; void *p = &x; long y = (long)p; int *q = (int *)y; char *c = (char *)0; return *q + (c == 0); }
