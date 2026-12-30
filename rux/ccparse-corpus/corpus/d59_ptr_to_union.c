union U { int i; };
union U *p;
int main(void) { return p->i; }
