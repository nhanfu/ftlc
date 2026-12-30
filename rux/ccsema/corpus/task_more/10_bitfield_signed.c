struct B { int x : 4; };
int main(void) { struct B s; s.x = -3; return s.x + 10; }
