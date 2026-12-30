struct S { char c; int i; long l; };
int main(void) { struct S x; return (int)_Alignof(char) + (int)_Alignof(struct S) + (int)_Alignof(x) + (int)_Alignof(long *); }
