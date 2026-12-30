int f(int a) { switch (a) { case -3: return 1; case 100: return 2; default: break; } return 3; }
int main(void) { return f(100); }
