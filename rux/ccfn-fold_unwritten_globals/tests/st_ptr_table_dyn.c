static const char *names[] = {"zero", "one", "two"};
int f(int i) { return names[i][0] + names[1][1]; }
int main(void) { return f(2); }
