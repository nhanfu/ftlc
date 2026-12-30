int main(void) {
  int i = 0, s = 0;
again:
  s += i;
  i++;
  if (i < 5) goto again;
  return s;
}
