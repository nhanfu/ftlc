int counter = 7;
int table[4] = {1, 2, 3, 4};
const char* text = "hello\tworld";
int get(int i) { return table[i] + counter; }
int by_ptr() { int* p = &counter; return *p + get(2); }
int main() { return by_ptr() + text[1]; }
