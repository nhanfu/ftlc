static char small = 7;
long f(void) { return *(long *)&small; }
int main(void) { return (int)f(); }
