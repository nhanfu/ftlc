static signed char sc = -5;
static short ss = -300;
static unsigned short us = 65000;
static long sl = -7;
static unsigned int ui = 4000000000u;
static int si = -9;
int f(void) { return sc + ss + us + (int)sl + (int)(ui >> 28) + si; }
int main(void) { return f(); }
