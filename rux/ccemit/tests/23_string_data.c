char *s = "hi\n";
int main(void) {
  int n = 0;
  int i;
  for (i = 0; s[i]; i = i + 1) n = n + s[i];
  return n;
}
