volatile int *p;
int * volatile q;
int main(void) { return *p + *q; }
