int f(void) { return '\377' + '\xff' * 256 + '\200'; }
int main(void) { return f(); }
