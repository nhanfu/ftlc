int main(void) {
  typedef unsigned short W;
  W x = 2;
  {
    typedef W V;
    V y = x;
    x = y + 1;
  }
  return x;
}
