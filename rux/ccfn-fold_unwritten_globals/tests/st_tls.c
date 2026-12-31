static _Thread_local int tl = 3;
int f(void) { return tl; }
int main(void) { return f(); }
