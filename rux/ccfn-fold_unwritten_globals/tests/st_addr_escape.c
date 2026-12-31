static int buf = 5;
void sink(int *p);
int f(void) { sink(&buf); return buf; }
int main(void) { return f(); }
void sink(int *p) { *p = 7; }
