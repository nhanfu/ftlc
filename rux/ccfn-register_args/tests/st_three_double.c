struct T { double x, y, z; };
double k(struct T t) { return t.x + t.y * t.z; }
int main(void) { struct T t; t.x = 1.0; t.y = 2.0; t.z = 3.0; return (int)k(t); }
