int a = -3;
float f = 1.5f;
double d = -2.25;
char s[] = "a\nb";
char *sp = "xy";
int arr[4] = {1, -2, 3};
int *q = arr + 2;
int main(void) {
  static int n = 4;
  if (1) {
    static int m = 2;
    n = n + m;
  }
  return a + (int)f + (int)d + s[1] + sp[0] + *q + n + arr[0];
}
