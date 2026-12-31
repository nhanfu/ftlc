extern void exit(int);
void f(int x) {
  x = x + 1;
  exit(x);
}
int main(void) { f(0); return 0; }
