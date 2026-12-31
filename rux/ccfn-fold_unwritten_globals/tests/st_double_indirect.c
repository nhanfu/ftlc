static int v = 5;
static int *p = &v;
static int **pp = &p;
int f(void) { return **pp + *p; }
int main(void) { return f(); }
