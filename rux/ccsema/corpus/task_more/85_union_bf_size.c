union U { unsigned a : 3; unsigned b : 9; char c; };
int main(void) { return sizeof(union U); }
