unsigned f(unsigned a) { unsigned x = a; x -= 3; x++; return x; }
int main(void) { return (int)f(1u); }
