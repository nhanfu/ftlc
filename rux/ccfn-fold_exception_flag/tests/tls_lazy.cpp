// thread_local with a dynamic initializer: a lazy guard flag (lazy_guards)
int init_val();
thread_local int tv = init_val();
int get() { return tv; }
int setv(int x) { tv = x; return tv + 1; }
int twice(int y) { int a = get(); int b = setv(y); return a + b + get(); }
int main() { return twice(3) + get(); }
