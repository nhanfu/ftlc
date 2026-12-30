int main(void) { unsigned u = 1; long l = -1; unsigned long ul = 5; return (u < l) + (l < ul) + (u + l < 0) + (unsigned)(u - 2 > 0); }
