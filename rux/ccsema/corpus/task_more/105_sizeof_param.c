int f(int a[3], char s[]) { return sizeof a + sizeof s; }
int main(void) { int x[5]; return f(x, 0); }
