// attributes that change no layout are dropped as before
int f(void) __attribute__((noreturn, unused));
int f(void) { return 1; }
