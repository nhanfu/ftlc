int f(int x); int g(int x); int h(long x);
volatile int sink;
void f(int x) {
  switch (x) {
    case 3: sink = 10; break;
    default: sink = 20; break;
  }
}
int g(int x) {
  switch (x) {
    case 0: return 5;
    default: return 7;
  }
}
int h(long x) {
  switch (x) {
    case 2: sink = 1; break;
    default: sink = 2; break;
  }
  return 0;
}
int main(void){return f(0)+g(0)+h(0);}
