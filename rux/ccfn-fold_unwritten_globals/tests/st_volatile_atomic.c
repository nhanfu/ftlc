static volatile int vol = 4;
static _Atomic int at = 6;
int f(void) { return vol + at; }
int main(void) { return f(); }
