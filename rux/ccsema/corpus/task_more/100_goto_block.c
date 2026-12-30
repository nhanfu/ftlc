int main(void) { int s = 0; goto in; { int x = 5; in: x = 2; s += x; } return s; }
