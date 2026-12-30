int main(void) { unsigned long a = 0xfedcba9876543210UL; long b = -7; return (int)(a >> 32) + (int)(a / 1000) + (int)(b / 3) + (int)(b % 4); }
