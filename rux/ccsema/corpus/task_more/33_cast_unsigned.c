int main(void) { unsigned x = 4294967295u; int y = (int)x; unsigned char c = (unsigned char)x; return (y == -1) + c; }
