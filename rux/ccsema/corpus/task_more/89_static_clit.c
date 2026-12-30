int f(void) { static int *p = &(int){7}; return *p; }
int main(void) { return f(); }
