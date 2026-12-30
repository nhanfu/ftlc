int loop(int n) {
  int s = 0, i = 0;
top:
  if (i >= n) goto done;
  s += i;
  i++;
  goto top;
done:
  return s;
}
int main(void) { return loop(10); }
