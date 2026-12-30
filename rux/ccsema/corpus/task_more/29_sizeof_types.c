struct P { char a; int b; };
int main(void) { return sizeof(struct P) + sizeof(int[3]) + sizeof(long) + sizeof(short) + sizeof(unsigned char); }
