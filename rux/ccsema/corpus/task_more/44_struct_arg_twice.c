struct P { int x; int y; };
int f(struct P a, struct P b) { return a.x + b.x * 10; }
int main(void) { struct P q = {2, 3}; return f(q, q); }
