int k[8];
int h(int x) {
  int y = x;
  k[0] = y++;
  k[1] = y;
  k[2] = y--;
  k[3] = y;
  k[4] = y++;
  k[5] = y;
  return k[0] + k[2] + k[4];
}
int main(void) { return h(3); }
