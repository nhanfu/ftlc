union U { int i; char c; };
int main(void) { union U u = {7}; return u.i; }
