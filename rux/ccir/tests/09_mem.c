int g = 7;
long h;
int arr[10];
struct Pair { int a; long b; };
struct Pair p;
int f(int i) {
  arr[i] = arr[i + 1] + g;
  p.a = i;
  p.b = arr[i];
  return p.a + (int)p.b;
}
int main(void) { for (int i = 0; i < 5; i++) arr[i] = i * 2; h = f(2); return (int)h + arr[3]; }
