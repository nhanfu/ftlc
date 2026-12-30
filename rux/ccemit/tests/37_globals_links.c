char g1[] = "abc\n\t\x41\101";
char *g2 = "hello world";
char *g3[] = { "one", "two,three", "four(five)", "" };
char g4[8] = { 'a', 'b', 0 };
int arr[5] = { 5, 4, 3, 2, 1 };
int *mid = &arr[2];
int *neg = &arr[2] - 1;
struct P { int *p; char *s; };
struct P gp = { &arr[4], "struct" };
int main(void) {
  int s = 0;
  for (int i = 0; g1[i]; i++) s += g1[i];
  for (int i = 0; g2[i]; i++) s += g2[i];
  for (int i = 0; i < 4; i++) for (int j = 0; g3[i][j]; j++) s += g3[i][j];
  s += *mid * 10 + *neg * 100 + *gp.p * 1000 + gp.s[0];
  return s & 127;
}
