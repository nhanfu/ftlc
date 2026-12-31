int g;

int f(int used, int unused_param, int _skip) {
  int a;
  int b = 1, c = b;
  int *p = 0;
  int arr[4];
  static int s;
  const int k = 3;
  int _ignored = 2;
  int maybe = 1; (void)maybe;
  return used + c;
}

void h(void) {
  int x = 1;
  {
    int y = 2;
  }
  x = 3;
}

int main(int argc, char **argv) {
  return 0;
}
