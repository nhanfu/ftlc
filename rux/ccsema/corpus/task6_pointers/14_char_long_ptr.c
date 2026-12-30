int main(void) { char c = 0; char *cp = &c; *cp = 65; long x = 5; long *lp = &x; return c + (int)*lp; }
