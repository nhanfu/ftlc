int f(void) { return "hello"[2] + *(int *)("abcdefg" + 1); }
int main(void) { return f(); }
