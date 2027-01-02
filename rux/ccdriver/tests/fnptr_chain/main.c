// A function pointer chosen at run time among several functions, passed to another file: the dispatch chain that
// turns its id into an address has one compare per function, and each must keep the id.
typedef int (*fn)(int);
static int a1(int x) { return x + 1; }
static int a2(int x) { return x + 2; }
static int a3(int x) { return x + 3; }
fn table[3] = { a1, a2, a3 };
void take(fn f);
volatile int key = 1;
void pick(void) {
  int k = key;
  fn f = 0;
  if (k > 0) f = a3;
  if (k < 0) f = a2;
  take(f);
}
int main(void) { pick(); key = -1; pick(); key = 0; pick(); return a1(0) - 1; }
